"""Command dispatch and the stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from analytics import stats
from history import History
from mutations import apply_add, apply_delete, apply_update
from parser import parse_mode, parse_stop, parse_uint, tokenize
from query import best_route, list_legs
from ranking import rank
from store import Store


def route_lines(store, src, dst):
    found = best_route(store, src, dst)
    if found is None:
        return ["ERR NO_ROUTE"]
    ids = " ".join(str(item) for item in found[2])
    return ["ROUTE %d %d %d %s" % (len(found[2]), found[0], found[1], ids)]


def dispatch(cmd, args, store, history):
    if cmd == "ADD":
        if len(args) != 5:
            return ["ERR BAD_ARGS"]
        mode = parse_mode(args[0])
        if mode is None:
            return ["ERR BAD_MODE"]
        src = parse_stop(args[1])
        dst = parse_stop(args[2])
        dist = parse_uint(args[3])
        dur = parse_uint(args[4])
        if src is None or dst is None or dist is None or dur is None:
            return ["ERR BAD_ARGS"]
        if dist <= 0 or dur <= 0:
            return ["ERR BAD_ARGS"]
        return apply_add(store, history, mode, src, dst, dist, dur)
    if cmd == "UPD":
        if len(args) != 3:
            return ["ERR BAD_ARGS"]
        leg_id = parse_uint(args[0])
        dist = parse_uint(args[1])
        dur = parse_uint(args[2])
        if leg_id is None or dist is None or dur is None:
            return ["ERR BAD_ARGS"]
        if leg_id == 0:
            return ["ERR BAD_ID"]
        if dist <= 0 or dur <= 0:
            return ["ERR BAD_ARGS"]
        return apply_update(store, history, leg_id, dist, dur)
    if cmd == "DEL":
        if len(args) != 1:
            return ["ERR BAD_ARGS"]
        leg_id = parse_uint(args[0])
        if leg_id is None:
            return ["ERR BAD_ARGS"]
        if leg_id == 0:
            return ["ERR BAD_ID"]
        return apply_delete(store, history, leg_id)
    if cmd == "LIST":
        if len(args) != 2:
            return ["ERR BAD_ARGS"]
        mode = parse_mode(args[0])
        if mode is None:
            return ["ERR BAD_MODE"]
        limit = parse_uint(args[1])
        if limit is None:
            return ["ERR BAD_ARGS"]
        rows = list_legs(store, mode, limit)
        rows.append("END " + str(len(rows)))
        return rows
    if cmd == "ROUTE":
        if len(args) != 2:
            return ["ERR BAD_ARGS"]
        src = parse_stop(args[0])
        dst = parse_stop(args[1])
        if src is None or dst is None:
            return ["ERR BAD_ARGS"]
        if src == dst:
            return ["ERR SAME_STOP"]
        return route_lines(store, src, dst)
    if cmd == "RANK":
        if len(args) != 2:
            return ["ERR BAD_ARGS"]
        mode = parse_mode(args[0])
        if mode is None:
            return ["ERR BAD_MODE"]
        limit = parse_uint(args[1])
        if limit is None or limit == 0:
            return ["ERR BAD_ARGS"]
        return rank(store, mode, limit)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR BAD_ARGS"]
        return stats(store)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR BAD_ARGS"]
        undone = history.undo(store)
        if undone is None:
            return ["ERR EMPTY_HISTORY"]
        return ["OK " + str(undone)]
    return ["ERR UNKNOWN_CMD"]


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for row in dispatch(tokens[0], tokens[1:], store, history):
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
