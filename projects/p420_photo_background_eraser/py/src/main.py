"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import history
import mutations
import parser
import query
import store

MUTATING = ("INIT", "SET", "RECT", "FLOOD", "CROP")

HANDLERS = {
    "INIT": mutations.op_init,
    "SET": mutations.op_set,
    "RECT": mutations.op_rect,
    "FLOOD": mutations.op_flood,
    "CROP": mutations.op_crop,
}


def dispatch(engine, undo, cmd, args):
    if cmd == "UNDO":
        if history.rollback(undo, engine):
            return (True, "OK UNDO")
        return (False, "ERR EMPTY_HISTORY")
    if cmd == "QUERY":
        return query.op_query(engine, args)
    handler = HANDLERS.get(cmd)
    if handler is None:
        return (False, "ERR UNKNOWN_CMD")
    snap = history.capture(engine)
    ok, text = handler(engine, args)
    if ok:
        history.commit(undo, snap)
    return (ok, text)


def run(stream):
    engine = store.Engine()
    undo = history.History(parser.MAX_UNDO)
    while True:
        line = stream.readline()
        if line == "":
            break
        kind, payload, args = parser.parse_line(line)
        if kind == "skip":
            continue
        if kind == "quit":
            break
        if kind == "err":
            print("ERR " + payload)
            continue
        ok, text = dispatch(engine, undo, payload, args)
        print(text)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
