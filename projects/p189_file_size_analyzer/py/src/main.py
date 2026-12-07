"""stdin -> stdout command router for the file size analyzer."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import new_history
from store import Store

HELP = "ADD UPDATE DEL UNDO GET LIST TOP STATS EXT CAP QUIT"


def dispatch(store, hist, tokens):
    name = tokens[0]
    args = tokens[1:]
    if name == "ADD":
        return mutations.cmd_add(store, hist, args)
    if name == "UPDATE":
        return mutations.cmd_update(store, hist, args)
    if name == "DEL":
        return mutations.cmd_del(store, hist, args)
    if name == "CAP":
        return mutations.cmd_cap(store, hist, args)
    if name == "UNDO":
        return mutations.cmd_undo(store, hist, args)
    if name == "GET":
        return query.cmd_get(store, args)
    if name == "LIST":
        return query.cmd_list(store, args)
    if name == "TOP":
        return query.cmd_top(store, args)
    if name == "STATS":
        return analytics.cmd_stats(store, args)
    if name == "EXT":
        return analytics.cmd_ext(store, args)
    if name == "HELP":
        return ["OK " + HELP]
    return ["ERR BAD_CMD"]


def run(lines, out):
    store = Store()
    hist = new_history()
    for line in lines:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for response in dispatch(store, hist, tokens):
            out.append(response)
    return 0


def main(argv):
    data = sys.stdin.read()
    out = []
    status = run(data.splitlines(), out)
    text = "\n".join(out)
    if text:
        sys.stdout.write(text + "\n")
    return status


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
