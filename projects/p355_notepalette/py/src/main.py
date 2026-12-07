"""Command router and stdin -> stdout execution loop for NotePalette."""

import sys

import mutations
import query
import ranking
from analytics import aggregate, palette_stats
from history import History
from parser import arity, parse_uint, tokenize
from store import Store

MUTATING = ("PALETTE", "ADD", "DEL", "MOVE", "DUP")
PID_MIN = 1
PID_MAX = 999999


def stats_lines(store, toks):
    if not arity(toks, 1, 1):
        return ["ERR ARGS"]
    if toks[1].upper() == "ALL":
        agg = aggregate(store)
        line = "SA %d %d %d %d" % (agg["palettes"], agg["colors"],
                                   agg["avg"], agg["buckets"])
        return [line]
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    if pid is None:
        return ["ERR ARGS"]
    pal = store.get(pid)
    if pal is None:
        return ["ERR NOENT"]
    st = palette_stats(pal["colors"])
    line = "S %d %d %d %d %d %d %d" % (pid, st["n"], st["avg"], st["min"],
                                       st["max"], st["buckets"], st["contrast"])
    return [line]


def run(stream):
    store = Store()
    history = History()
    out = []
    for raw in stream:
        toks = tokenize(raw)
        if not toks:
            continue
        cmd = toks[0].upper()
        if cmd == "QUIT":
            break
        if cmd in MUTATING:
            snapshot = history.begin(store)
            ok, line = mutations.dispatch(store, cmd, toks)
            if ok:
                history.commit(snapshot, cmd)
            out.append(line)
            continue
        if cmd == "UNDO":
            ok, line = history.handle(store, toks)
            out.append(line)
            continue
        if cmd == "SHOW":
            out.extend(query.handle(store, toks))
            continue
        if cmd == "RANK":
            out.extend(ranking.handle(store, toks))
            continue
        if cmd == "STATS":
            out.extend(stats_lines(store, toks))
            continue
        out.append("ERR CMD")
    for line in out:
        print(line)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
