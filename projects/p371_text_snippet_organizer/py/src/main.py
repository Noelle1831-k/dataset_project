"""Command router and stdin to stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, hist, cmd, args):
    if cmd == "ADD":
        return mutations.op_add(st, hist, args)
    if cmd == "UPD":
        return mutations.op_upd(st, hist, args)
    if cmd == "RETAG":
        return mutations.op_retag(st, hist, args)
    if cmd == "DEL":
        return mutations.op_del(st, hist, args)
    if cmd == "UNDO":
        return history.op_undo(st, hist)
    if cmd == "GET":
        return query.op_get(st, args)
    if cmd == "TOP":
        return ranking.op_top(st, args)
    if cmd == "SEARCH":
        return query.op_search(st, args)
    if cmd == "STATS":
        return analytics.op_stats(st, args)
    if cmd == "WRAP":
        return analytics.op_wrap(st, args)
    return ["ERR UNKNOWN"]


def run(lines):
    st = store.make_store()
    hist = []
    rows = []
    for raw in lines:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = parser.tokenize(line)
        cmd = tokens[0]
        args = tokens[1:]
        if cmd == "QUIT":
            break
        for row in dispatch(st, hist, cmd, args):
            rows.append(row)
    return rows


def main():
    data = sys.stdin.read()
    for row in run(data.splitlines()):
        print(row)


if __name__ == "__main__":
    main()
