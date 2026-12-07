"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import parse_ident, parse_int, tokenize
from store import Store

def handle_stats(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    if iid is None:
        return ["ERR SYNTAX"]
    img = store.find_image(iid)
    if img is None:
        return ["ERR NO_IMG"]
    return [analytics.format_stats(img, analytics.compute_stats(img))]

def handle_undo(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    if iid is None:
        return ["ERR SYNTAX"]
    img = store.find_image(iid)
    if img is None:
        return ["ERR NO_IMG"]
    if not history.undo(img):
        return ["ERR HIST_EMPTY"]
    return ["OK UNDO %s rev=%d" % (img.id, img.rev)]

def handle_top(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    if iid is None:
        return ["ERR SYNTAX"]
    img = store.find_image(iid)
    if img is None:
        return ["ERR NO_IMG"]
    k = parse_int(args[1], 1, 100)
    if k is None:
        return ["ERR ARG"]
    if k > img.n:
        return ["ERR RANGE"]
    return ranking.render_top(img, k)

def dispatch(store, toks):
    cmd = toks[0]
    args = toks[1:]
    if cmd == "DEF":
        return mutations.define(store, args)
    if cmd == "LOAD":
        return mutations.load(store, args)
    if cmd == "APPLY":
        return mutations.apply(store, args)
    if cmd == "MIX":
        return mutations.mix(store, args)
    if cmd == "UNDO":
        return handle_undo(store, args)
    if cmd == "STATS":
        return handle_stats(store, args)
    if cmd == "TOP":
        return handle_top(store, args)
    if cmd == "LIST":
        if args:
            return ["ERR SYNTAX"]
        return query.cmd_list(store)
    return ["ERR SYNTAX"]

def run(lines):
    store = Store()
    out = []
    for raw in lines:
        toks = tokenize(raw)
        if not toks:
            continue
        if toks[0] == "QUIT":
            out.append("BYE")
            break
        out.extend(dispatch(store, toks))
    return out

def main():
    data = sys.stdin.read()
    lines = data.split("\n")
    out = run(lines)
    for line in out:
        print(line)

if __name__ == "__main__":
    main()
