# wkbai - run a map recipe through the wkbai-author MCP server, as an agent does
#
# A recipe is a JSON file: {"name": "<the map's name>", "about": "...", "calls": [[tool, {args}], ...]}.
# Every "{map}" in the calls' arguments becomes the map's name (--name changes it), so a recipe
# can be built again under another name without touching the user's map. The examples beside
# this file (examples\*.json) are whole maps made this way; see examples\README.md.
#
#   python run_recipe.py <recipe.json> --game-path "<Warrior Kings Battles folder>"
#       [--exe <wkbai.exe>] [--work <folder>] [--user-path <folder>] [--name <map name>]
#       [--out <folder>] [--skip preview,live_open,...] [--only plan_terrain,...]
#
# Each reply's text goes to <out>\<n>_<tool>.json and its pictures to <out>\<n>_<tool>_<i>.png;
# a summary line per call is printed. The exit code is 1 if a call failed (an error reply), else 0.
#
# Licensed under the GNU General Public License 3 (as wkbai). wkbai is not affiliated with or
# endorsed by the makers of Warrior Kings: Battles.
import argparse, base64, json, os, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))


def substitute(value, name):
    if isinstance(value, str):
        return value.replace("{map}", name)
    if isinstance(value, list):
        return [substitute(v, name) for v in value]
    if isinstance(value, dict):
        return {k: substitute(v, name) for k, v in value.items()}
    return value


def main():
    ap = argparse.ArgumentParser(description="Run a wkbai map recipe through the wkbai-author MCP server.")
    ap.add_argument("recipe")
    ap.add_argument("--game-path", required=True)
    ap.add_argument("--exe")
    ap.add_argument("--work")
    ap.add_argument("--user-path")
    ap.add_argument("--name")
    ap.add_argument("--out")
    ap.add_argument("--skip", default="")
    ap.add_argument("--only", default="")
    a = ap.parse_args()

    with open(a.recipe, encoding="utf-8") as f:
        recipe = json.load(f)
    name = a.name or recipe["name"]
    skip = {s for s in a.skip.split(",") if s}
    only = {s for s in a.only.split(",") if s}
    calls = [(t, substitute(args, name)) for t, args in recipe["calls"]
             if t not in skip and (not only or t in only)]
    out = a.out or os.path.join(os.getcwd(), "recipe-out", name)
    os.makedirs(out, exist_ok=True)

    server = [sys.executable, "-I", os.path.join(HERE, "wkbai_author_mcp.py"), "--game-path", a.game_path]
    for flag, value in (("--exe", a.exe), ("--work", a.work), ("--user-path", a.user_path)):
        if value:
            # absolute: the game runs inside the work folder, where a relative path means something else
            server += [flag, value if flag == "--exe" and not os.path.exists(value) else os.path.abspath(value)]
    p = subprocess.Popen(server, stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8")
    ids = [0]

    def rpc(method, params=None):
        ids[0] += 1
        msg = {"jsonrpc": "2.0", "id": ids[0], "method": method}
        if params is not None:
            msg["params"] = params
        p.stdin.write(json.dumps(msg) + "\n")
        p.stdin.flush()
        line = p.stdout.readline()
        if not line:
            raise SystemExit("the wkbai-author server ended")
        return json.loads(line)

    failed = 0
    try:
        rpc("initialize", {})
        for n, (tool, args) in enumerate(calls):
            t0 = time.time()
            r = rpc("tools/call", {"name": tool, "arguments": args})
            res = r.get("result") or {"isError": True, "content": [{"type": "text", "text": json.dumps(r.get("error"))}]}
            base = os.path.join(out, "%02d_%s" % (n, tool))
            texts, pictures = [], 0
            for c in res.get("content", []):
                if c.get("type") == "text":
                    texts.append(c["text"])
                elif c.get("type") == "image":
                    with open("%s_%d.png" % (base, pictures), "wb") as f:
                        f.write(base64.b64decode(c["data"]))
                    pictures += 1
            with open(base + ".json", "w", encoding="utf-8") as f:
                f.write("\n".join(texts))
            err = bool(res.get("isError"))
            failed += err
            head = " ".join(texts)[:300].replace("\n", " ")
            print("%2d %-18s %s %d picture(s) %5.1f s  %s" % (n, tool, "ERROR" if err else "ok   ", pictures, time.time() - t0, head))
            sys.stdout.flush()
    finally:
        p.stdin.close()
        try:
            p.wait(timeout=60)
        except subprocess.TimeoutExpired:
            p.kill()
    print("%s: %d call(s), %d failed; replies in %s" % (name, len(calls), failed, out))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
