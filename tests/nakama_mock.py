"""A stand-in for a Nakama server (Heroic Labs) for wkbai's matchmaking tests: the parts of
Nakama's API wkbai uses (wkbai/matchmaking/NakamaService.cpp), on 127.0.0.1 only, Python's
standard library only.

    POST /v2/account/authenticate/device?create=true   Basic <server key>:  {"id": device id}
    PUT  /v2/storage                                    write objects (Bearer token)
    GET  /v2/storage/<collection>                       publicly readable objects of every user
    PUT  /v2/storage/delete                             delete objects
    GET  /ws?token=...                                  the realtime socket (JSON envelopes):
         match_create, match_join, match_leave, match_data_send -> match, match_data,
         match_presence_event

It follows Nakama's JSON as documented (int64 op codes as strings, bytes as base64, RFC 3339
times); it is no substitute for a test against a real server. Prints what happens.

Run: python tests/nakama_mock.py [port] [options]   (default 7350)
    --damaged      listings of any shape
    --crowded      150 listings of games long gone, then one of now ("Fresh")
    --clock=N      this server's clock N seconds ahead of the computer's
    --token-life=N a session token's seconds (3600)
    --slow         a slow line: about 250 messages a second to each player
    --no-acks      each side of a relayed game finds the other an older build, which doesn't say in
                   op 4 that it acknowledges the packets' messages (op 6)
"""
import asyncio
import base64
import hashlib
import json
import sys
import time
import uuid
from datetime import datetime, timezone
from email.utils import formatdate
from urllib.parse import urlparse, parse_qs

SERVER_KEY = 'defaultkey'
MAX_MESSAGE = 4096  # Nakama's socket.max_message_size_bytes: a larger one ends the connection
MAX_WAITING = 64    # Nakama's socket.outgoing_queue_size: who has more waiting is thrown out
PAGE = 100          # objects a storage listing gives at most


def option(name, default):
    return next((int(a.split('=', 1)[1]) for a in sys.argv if a.startswith('--%s=' % name)), default)


CLOCK = option('clock', 0)
TOKEN_LIFE = option('token-life', 3600)
SLOW = '--slow' in sys.argv
NO_ACKS = '--no-acks' in sys.argv
users = {}       # device id: user id
tokens = {}      # token: (user id, when it ends)
storage = {}     # (collection, key, user id): object
matches = {}     # match id: {session id: presence}
sockets = {}     # session id: (its Outgoing, presence)
stats = {'match_data': 0, 'match_data_bytes': 0, 'acks': 0}


def log(*args):
    print('NAKAMA-MOCK', *args, flush=True)


def now():
    return time.time() + CLOCK


def now_text(ago=0):
    return datetime.fromtimestamp(now() - ago, timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')


def make_token(user_id):
    def b64(d):
        return base64.urlsafe_b64encode(json.dumps(d).encode()).rstrip(b'=').decode()
    token = b64({'alg': 'HS256', 'typ': 'JWT'}) + '.' + b64({'uid': user_id, 'usn': 'u' + user_id[:8], 'exp': int(now()) + TOKEN_LIFE, 'n': uuid.uuid4().hex}) + '.sig'
    tokens[token] = (user_id, now() + TOKEN_LIFE)
    return token


async def respond(writer, status, body, headers=None):
    data = json.dumps(body).encode() if not isinstance(body, bytes) else body
    reason = {200: 'OK', 400: 'Bad Request', 401: 'Unauthorized', 404: 'Not Found'}.get(status, 'OK')
    head = f'HTTP/1.1 {status} {reason}\r\nContent-Type: application/json\r\nContent-Length: {len(data)}\r\nDate: {formatdate(now(), usegmt=True)}\r\nConnection: close\r\n'
    for k, v in (headers or {}).items():
        head += f'{k}: {v}\r\n'
    writer.write(head.encode() + b'\r\n' + data)
    await writer.drain()
    writer.close()


def token_user(token):
    user, end = tokens.get(token, (None, 0))
    return user if now() < end else None


def bearer(headers):
    auth = headers.get('authorization', '')
    return token_user(auth[7:]) if auth.startswith('Bearer ') else None


async def handle_http(method, path, query, headers, body, writer):
    if method == 'POST' and path == '/v2/account/authenticate/device':
        auth = headers.get('authorization', '')
        if not auth.startswith('Basic ') or base64.b64decode(auth[6:]).decode() != SERVER_KEY + ':':
            return await respond(writer, 401, {'error': 'Server key invalid', 'code': 16})
        device = json.loads(body or b'{}').get('id', '')
        if len(device) < 10:
            return await respond(writer, 400, {'error': 'Device ID invalid', 'code': 3})
        created = device not in users
        users.setdefault(device, str(uuid.uuid4()))
        log('authenticated device', device, 'user', users[device], 'created' if created else '')
        return await respond(writer, 200, {'created': created, 'token': make_token(users[device]), 'refresh_token': 'r'})
    user = bearer(headers)
    if user is None:
        return await respond(writer, 401, {'error': 'Auth token invalid', 'code': 16})
    if method == 'PUT' and path == '/v2/storage':
        acks = []
        for o in json.loads(body).get('objects', []):
            json.loads(o['value'])  # Nakama takes JSON objects only
            k = (o['collection'], o['key'], user)
            old = storage.get(k)
            storage[k] = {'collection': o['collection'], 'key': o['key'], 'user_id': user, 'value': o['value'],
                          'version': uuid.uuid4().hex, 'permission_read': o.get('permission_read', 1),
                          'permission_write': o.get('permission_write', 1),
                          'create_time': old['create_time'] if old else now_text(),
                          # as Nakama: an unchanged value is no write, its update_time stays
                          'update_time': old['update_time'] if old and old['value'] == o['value'] else now_text()}
            acks.append({'collection': o['collection'], 'key': o['key'], 'version': storage[k]['version'], 'user_id': user})
            log('storage write', o['collection'], o['key'], 'by', user, o['value'][:160])
        return await respond(writer, 200, {'acks': acks})
    if method == 'PUT' and path == '/v2/storage/delete':
        for o in json.loads(body).get('object_ids', []):
            storage.pop((o['collection'], o['key'], user), None)
            log('storage delete', o['collection'], o['key'], 'by', user)
        return await respond(writer, 200, {})
    if method == 'GET' and path.startswith('/v2/storage/'):
        collection = path[len('/v2/storage/'):]
        owner = query.get('user_id', [''])[0]
        objects = [o for (c, k, u), o in storage.items() if c == collection and (o['permission_read'] == 2 or u == user)
                   and (not owner or u == owner)]
        limit, at = min(int(query.get('limit', [PAGE])[0]), PAGE), int(query.get('cursor', ['+0'])[0].lstrip('+/='))
        cursor = '+/=%d' % (at + limit) if at + limit < len(objects) else ''  # (to be URL-encoded)
        return await respond(writer, 200, {'objects': objects[at:at + limit], 'cursor': cursor})
    return await respond(writer, 404, {'error': 'Not found', 'code': 5})


# WebSocket --------------------------------------------------------------------------------

async def ws_send(writer, obj):
    data = json.dumps(obj).encode()
    head = bytes([0x81])
    n = len(data)
    if n < 126:
        head += bytes([n])
    elif n < 65536:
        head += bytes([126]) + n.to_bytes(2, 'big')
    else:
        head += bytes([127]) + n.to_bytes(8, 'big')
    writer.write(head + data)
    await writer.drain()


class Outgoing:
    """What waits for a player, as in Nakama: more than MAX_WAITING, and its connection is ended"""
    def __init__(self, writer, user):
        self.writer, self.user, self.queue = writer, user, asyncio.Queue(MAX_WAITING)
        self.task = asyncio.create_task(self.run())

    async def run(self):
        n = 0
        try:
            while True:
                await ws_send(self.writer, await self.queue.get())
                n += 1
                if SLOW and n % 4 == 0:
                    await asyncio.sleep(0.015)
        except ConnectionError:
            pass

    async def send(self, obj):
        try:
            self.queue.put_nowait(obj)
        except asyncio.QueueFull:
            log('outgoing queue full: thrown out', self.user)
            self.writer.close()


async def ws_read(reader):
    """The next message's text, or None when closed"""
    message = b''
    while True:
        h = await reader.readexactly(2)
        opcode, n = h[0] & 0x0F, h[1] & 0x7F
        if n == 126:
            n = int.from_bytes(await reader.readexactly(2), 'big')
        elif n == 127:
            n = int.from_bytes(await reader.readexactly(8), 'big')
        mask = await reader.readexactly(4) if h[1] & 0x80 else b'\0\0\0\0'
        payload = bytes(b ^ mask[i % 4] for i, b in enumerate(await reader.readexactly(n)))
        if opcode == 8:
            return None
        if opcode in (9, 10):
            continue
        message += payload
        if h[0] & 0x80:
            return message.decode()


async def leave(session, match_id):
    members = matches.get(match_id)
    if not members or session not in members:
        return
    presence = members.pop(session)
    for other in members:
        if other in sockets:
            await sockets[other][0].send({'match_presence_event': {'match_id': match_id, 'leaves': [presence]}})
    log('match leave', match_id, presence['user_id'])
    if not members:
        matches.pop(match_id, None)


async def handle_ws(user, reader, writer):
    session = str(uuid.uuid4())
    presence = {'user_id': user, 'session_id': session, 'username': 'u' + user[:8]}
    out = Outgoing(writer, user)
    sockets[session] = (out, presence)
    log('socket open', user)
    try:
        while True:
            text = await ws_read(reader)
            if text is None:
                break
            if len(text.encode()) > MAX_MESSAGE:
                log('message too large', len(text), 'from', user)
                break
            m = json.loads(text)
            cid = m.get('cid')
            if 'match_create' in m:
                match_id = str(uuid.uuid4()) + '.'
                matches[match_id] = {session: presence}
                log('match create', match_id, 'by', user)
                await out.send({'cid': cid, 'match': {'match_id': match_id, 'authoritative': False, 'label': '', 'size': 1, 'self': presence, 'presences': []}})
            elif 'match_join' in m:
                match_id = m['match_join'].get('match_id')
                members = matches.get(match_id)
                if members is None:
                    await out.send({'cid': cid, 'error': {'code': 4, 'message': 'Match not found'}})
                    continue
                others = list(members.values())
                members[session] = presence
                log('match join', match_id, 'by', user)
                await out.send({'cid': cid, 'match': {'match_id': match_id, 'authoritative': False, 'label': '', 'size': len(members), 'self': presence, 'presences': others}})
                for other in members:
                    if other != session and other in sockets:
                        await sockets[other][0].send({'match_presence_event': {'match_id': match_id, 'joins': [presence]}})
            elif 'match_leave' in m:
                await leave(session, m['match_leave'].get('match_id'))
                if cid:
                    await out.send({'cid': cid})
            elif 'match_data_send' in m:
                d = m['match_data_send']
                members = matches.get(d.get('match_id'), {})
                if session not in members:
                    continue
                targets = [p['session_id'] for p in d.get('presences') or []] or [s for s in members if s != session]
                raw = base64.b64decode(d.get('data', ''))
                op = int(d.get('op_code', 0))
                if op == 4 and NO_ACKS:
                    d['data'] = ''
                if op == 6:
                    stats['acks'] += 1
                    if stats['acks'] == 1:
                        log('packets acknowledged')
                elif op != 1:
                    log('match data op', op, 'from', user, raw[:200])
                else:
                    stats['match_data'] += 1
                    stats['match_data_bytes'] += len(raw)
                if op == 1 and stats['match_data'] % 200 == 1:
                    log('match data relayed', stats['match_data'], 'messages', stats['match_data_bytes'], 'bytes')
                for t in targets:
                    if t in members and t in sockets:
                        await sockets[t][0].send({'match_data': {'match_id': d['match_id'], 'presence': presence,
                                                                     'op_code': str(op), 'data': d.get('data', ''), 'reliable': True}})
            elif cid:
                await out.send({'cid': cid, 'error': {'code': 3, 'message': 'not in the mock'}})
    except (asyncio.IncompleteReadError, ConnectionError):
        pass
    finally:
        for match_id in list(matches):
            await leave(session, match_id)
        sockets.pop(session, None)
        out.task.cancel()
        writer.close()
        log('socket closed', user, 'relayed so far', stats)


async def client(reader, writer):
    try:
        request = await reader.readuntil(b'\r\n\r\n')
    except (asyncio.IncompleteReadError, asyncio.LimitOverrunError, ConnectionError):
        writer.close()
        return
    lines = request.decode('latin-1').split('\r\n')
    method, target, _ = lines[0].split(' ', 2)
    headers = {}
    for line in lines[1:]:
        if ':' in line:
            k, v = line.split(':', 1)
            headers[k.strip().lower()] = v.strip()
    url = urlparse(target)
    query = parse_qs(url.query)
    if url.path == '/ws' and headers.get('upgrade', '').lower() == 'websocket':
        user = token_user(query.get('token', [''])[0])
        if user is None:
            return await respond(writer, 401, {'error': 'Auth token invalid'})
        accept = base64.b64encode(hashlib.sha1((headers['sec-websocket-key'] + '258EAFA5-E914-47DA-95CA-C5AB0DC85B11').encode()).digest()).decode()
        writer.write(f'HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: {accept}\r\n\r\n'.encode())
        await writer.drain()
        return await handle_ws(user, reader, writer)
    length = int(headers.get('content-length', '0'))
    body = await reader.readexactly(length) if length else b''
    await handle_http(method, url.path, query, headers, body, writer)


def damaged_listings():
    """Listings as any player may write them: each once ended the game of who looked for games, or
    must be left out"""
    good = {'name': 'Damaged', 'match': 'none', 'version': 'x'}
    values = [dict(good, match=5), dict(good, match=None), dict(good, addresses=7), dict(good, players='many', name=[1]),
              dict(good, mods={'base': 5}), dict(good, mods={'mods': 5}), dict(good, mods={'mods': [5]}),
              dict(good, mods={'mods': [{'files': 'x', 'logic': 3, 'name': {}}]}), 5, []]
    for i, v in enumerate(values):
        o = {'collection': 'wkbai_games', 'key': 'game', 'user_id': 'damaged-%d' % i, 'value': json.dumps(v),
             'permission_read': 2, 'permission_write': 1, 'create_time': now_text(), 'update_time': '2099-01-01T00:00:00Z'}
        storage[('wkbai_games', 'game', o['user_id'])] = o
    storage[('wkbai_games', 'game', 'damaged')] = {'user_id': 5, 'value': 5, 'permission_read': 2}


def crowded_listings():
    for i in range(151):
        o = {'collection': 'wkbai_games', 'key': 'game', 'user_id': 'crowd-%d' % i,
             'value': json.dumps({'name': 'Fresh' if i == 150 else 'Gone', 'match': 'none', 'version': 'x'}),
             'permission_read': 2, 'permission_write': 1, 'create_time': now_text(3600), 'update_time': now_text(3600)}
        storage[('wkbai_games', 'game', o['user_id'])] = o


async def keep_fresh():
    while True:
        storage[('wkbai_games', 'game', 'crowd-150')]['update_time'] = now_text()
        await asyncio.sleep(10)


async def main(port):
    server = await asyncio.start_server(client, '127.0.0.1', port)
    log('listening on 127.0.0.1:%d' % port)
    if '--crowded' in sys.argv:
        crowded_listings()
        fresh = asyncio.create_task(keep_fresh())  # noqa: F841 (kept, or it may be collected)
    async with server:
        await server.serve_forever()


if __name__ == '__main__':
    if '--damaged' in sys.argv:
        damaged_listings()
    asyncio.run(main(int(sys.argv[1]) if len(sys.argv) > 1 and sys.argv[1].isdigit() else 7350))
