"""Puts one file on wkbai's Nexus Mods page (warriorkingsbattles/mods/3) by Nexus's v3 API
(https://api.nexusmods.com/openapi.yaml; the calls used are marked experimental there).

A new release is a new version of the file that is there already (--updates, with the number of
any version of that file: ?file_id= in its address on Nexus, or "file 11" in this script's
output). The version before it is archived, unless --keep-old:

    python -I packaging/nexus_upload.py <file> --updates 11 --name "wkbai 0.9.3 Prerelease Installer"
        --version 0.9.3 [--category main|optional|miscellaneous] [--description "..."]
        [--primary] [--keep-old] [--upload]

0.9.2's files: 11 the installer, 12 the zip, 13 the source (miscellaneous). --new-file instead of
--updates adds a file of its own, for something the page doesn't have yet.

Without --upload it only shows what it would do and changes nothing. The page's owner decides on
every upload.

The API key (https://www.nexusmods.com/settings/api-keys) is never a parameter and never printed.
Its owner stores it once, encrypted for their Windows account, in PowerShell:

    Read-Host "Nexus API key" -AsSecureString | ConvertFrom-SecureString | Set-Content "$env:APPDATA\\nexus-api-key.txt"

Standard library only.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path
from xml.sax.saxutils import escape

API = 'https://api.nexusmods.com/v3'
GAME, MOD = 'warriorkingsbattles', '3'
KEY_FILE = Path(os.environ.get('APPDATA', '.')) / 'nexus-api-key.txt'


def read_key():
    if not KEY_FILE.exists():
        sys.exit(f'no API key stored in {KEY_FILE} (see this script\'s head)')
    script = ('$s = Get-Content -LiteralPath $env:NEXUS_KEY_FILE | ConvertTo-SecureString;'
              '[Console]::Out.Write([System.Net.NetworkCredential]::new("", $s).Password)')
    r = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-Command', script], capture_output=True, text=True,
                       env=dict(os.environ, NEXUS_KEY_FILE=str(KEY_FILE)))
    if r.returncode or not r.stdout.strip():
        sys.exit(f'the API key in {KEY_FILE} could not be read: store it again')
    return r.stdout.strip()


def send(what, url, method='GET', body=None, headers=None, timeout=600):
    """(headers, body) of the answer; exits with the server's own words, never with the address (it may be a signed one)."""
    try:
        with urllib.request.urlopen(urllib.request.Request(url, data=body, method=method, headers=headers or {}), timeout=timeout) as r:
            return r.headers, r.read()
    except urllib.error.HTTPError as e:
        sys.exit(f'{what}: HTTP {e.code}: {e.read()[:800].decode("utf-8", "replace")}')
    except urllib.error.URLError as e:
        sys.exit(f'{what}: {e.reason}')


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('file', type=Path)
    how = ap.add_mutually_exclusive_group(required=True)
    how.add_argument('--updates', metavar='NUMBER', help='a new version of this file of the page (the number of any of its versions)')
    how.add_argument('--new-file', action='store_true', help='a file of its own, beside those the page has')
    ap.add_argument('--keep-old', action='store_true', help='with --updates: don\'t archive the version before it')
    ap.add_argument('--name', required=True)
    ap.add_argument('--version', required=True)
    ap.add_argument('--category', choices=('main', 'optional', 'miscellaneous'), default='main')
    ap.add_argument('--description', default='')
    ap.add_argument('--primary', action='store_true', help='the page\'s primary download (main files only)')
    ap.add_argument('--upload', action='store_true', help='really upload')
    args = ap.parse_args()
    if not re.fullmatch(r"[a-zA-Z0-9 _'().-]{1,50}", args.name):
        sys.exit('--name: at most 50 of letters, digits, space and _\'().-')
    if not re.fullmatch(r'[a-zA-Z0-9.-]{1,50}', args.version):
        sys.exit('--version: at most 50 of letters, digits, . and -')
    if len(args.description) > 255:
        sys.exit('--description: at most 255 characters')
    if args.primary and args.category != 'main':
        sys.exit('--primary: only a main file can be the primary download')
    if args.updates and not args.updates.isdigit():
        sys.exit('--updates: the file\'s number, such as 11')
    if args.keep_old and not args.updates:
        sys.exit('--keep-old: only with --updates')
    if '-github' in args.file.name:
        sys.exit(f'{args.file.name} has the update check: Nexus Mods doesn\'t allow it unless their staff said yes; take the one without "-github"')
    size = args.file.stat().st_size
    with open(args.file, 'rb') as f:
        digest = hashlib.file_digest(f, 'sha256').hexdigest()

    page = json.loads(send('the mod page', f'{API}/games/{GAME}/mods/{MOD}')[1])['data']
    print(f'page:     {page["name"]} by {page["uploader"]["name"]} ({page["status"]}), https://www.nexusmods.com/{GAME}/mods/{MOD}')
    print(f'file:     {args.file} ({size / 1e6:.1f} MB)\nSHA-256:  {digest}')
    print(f'as:       "{args.name}", version {args.version}, {args.category}{", primary download" if args.primary else ""}\ntext:     {args.description or "-"}')

    auth = {'apikey': read_key(), 'Accept': 'application/json', 'User-Agent': 'wkbai-release-upload'}

    def api(what, path, method='GET', data=None):
        body = None if data is None else json.dumps(data).encode()
        return json.loads(send(what, API + path, method, body, dict(auth, **({'Content-Type': 'application/json'} if body else {})))[1])['data']

    updated = None
    if args.updates:
        # (the number counts for the whole game: the file must be one of this page's)
        updated = api(f'file {args.updates}', f'/games/{GAME}/mod-file-versions/{args.updates}')['file']
        if updated['id'] not in [f['id'] for f in api('the page\'s files', f'/mods/{page["id"]}/files')['mod_files']]:
            sys.exit(f'file {args.updates} ("{updated["name"]}") is not on this page')
        there = api('the file\'s versions', f'/mod-files/{updated["id"]}/versions')['versions']
        print(f'updates:  "{updated["name"]}", which has ' + ', '.join(f'{v["version"]} ({v["category"]}, file {v["game_scoped_id"]})' for v in there)
              + ('' if args.keep_old else '; its latest version is archived'))
        if args.version in [v['version'] for v in there]:
            sys.exit(f'it has a version {args.version} already')
        # (catches the source given for a program; the installer and the zip are both main files: read the line above)
        if args.category not in [v['category'] for v in there]:
            sys.exit(f'none of its versions is a {args.category} file: wrong --updates or --category?')
    else:
        print('updates:  nothing, a file of its own')
    if not args.upload:
        print('nothing sent (--upload uploads it)')
        return

    up = api('starting the upload', '/uploads/multipart', 'POST', {'size_bytes': size, 'filename': args.file.name})
    part_size, urls, tags = int(up['part_size_bytes']), up['part_presigned_urls'], []
    if part_size * len(urls) < size:
        sys.exit('the server offers too few parts for this file')
    with open(args.file, 'rb') as f:
        for i, url in enumerate(urls, 1):
            head, _ = send(f'part {i}', url, 'PUT', f.read(part_size), {'Content-Type': 'application/octet-stream'})
            tags.append(head['ETag'])
            print(f'part {i} of {len(urls)}', flush=True)
    xml = '<CompleteMultipartUpload>' + ''.join(
        f'<Part><PartNumber>{i}</PartNumber><ETag>{escape(t)}</ETag></Part>' for i, t in enumerate(tags, 1)) + '</CompleteMultipartUpload>'
    answer = send('completing the upload', up['complete_presigned_url'], 'POST', xml.encode(), {'Content-Type': 'application/xml'})[1]
    if b'<Error>' in answer:  # (S3 may answer 200 with an error inside)
        sys.exit('completing the upload: ' + re.sub(r'<[^>]+>', ' ', answer.decode('utf-8', 'replace'))[:400])
    api('finalising the upload', f'/uploads/{up["id"]}/finalise', 'POST')
    end = time.time() + 900
    while api('waiting for the upload', f'/uploads/{up["id"]}')['state'] != 'available':
        if time.time() > end:
            sys.exit(f'upload {up["id"]} is not available after 15 minutes: no file was added to the page')
        time.sleep(5)
    entry = {'upload_id': up['id'], 'name': args.name, 'version': args.version, 'file_category': args.category,
             # (an installer or the source: nothing a mod manager could put into the game's folder)
             'allow_mod_manager_download': False, **({'description': args.description} if args.description else {})}
    if updated:
        path = f'/mod-files/{updated["id"]}/versions'
        entry['archive_existing_file'] = not args.keep_old
        if args.primary:  # (left out, the new version takes over from the one before it)
            entry['primary_mod_manager_download'] = True
    else:
        path = '/mod-files'
        entry.update(mod_id=page['id'], primary_mod_manager_download=args.primary)
    try:
        made = api('adding the file to the page', path, 'POST', entry)
    except SystemExit as e:
        # (the primary download may have to be one that mod managers may fetch)
        if not (args.primary and 'HTTP 422' in str(e) and 'mod_manager' in str(e)):
            raise
        print(e, '- again with mod manager downloads allowed')
        made = api('adding the file to the page', path, 'POST', dict(entry, allow_mod_manager_download=True))
    if updated:
        made = api('the new version', f'/mod-file-versions/{made["version"]["id"]}')
    print(f'on the page: "{made["name"]}", file {made["game_scoped_id"]}' + (f', version {made["version"]}, {made["category"]}' if updated else ''))


if __name__ == '__main__':
    main()
