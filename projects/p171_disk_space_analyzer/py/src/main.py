"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(verb, args, st, hist):
    if verb == "ADD":
        if len(args) != 3:
            return ["ERR SYNTAX"]
        name = parser.parse_name(args[0])
        size = parser.parse_uint(args[1])
        folder = parser.parse_dir(args[2])
        if name is None or size is None or folder is None:
            return ["ERR ARG"]
        return [mutations.op_add(st, hist, name, size, folder)]
    if verb == "UPD":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        eid = parser.parse_uint(args[0])
        size = parser.parse_uint(args[1])
        if eid is None or size is None or eid < 1:
            return ["ERR ARG"]
        return [mutations.op_update(st, hist, eid, size)]
    if verb == "DEL":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        eid = parser.parse_uint(args[0])
        if eid is None or eid < 1:
            return ["ERR ARG"]
        return [mutations.op_delete(st, hist, eid)]
    if verb == "UNDO":
        if len(args) > 1:
            return ["ERR SYNTAX"]
        count = 1
        if args:
            count = parser.parse_count(args[0], parser.MAX_UNDO)
            if count is None:
                return ["ERR ARG"]
        return [history.op_undo(st, hist, count)]
    if verb == "LIST":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        folder = args[0]
        if folder != "*" and parser.parse_dir(folder) is None:
            return ["ERR ARG"]
        floor = parser.parse_uint(args[1])
        if floor is None:
            return ["ERR ARG"]
        return query.list_rows(st, folder, floor)
    if verb == "TOP":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        k = parser.parse_count(args[0], parser.MAX_TOP)
        if k is None:
            return ["ERR ARG"]
        return ranking.top_rows(st, k)
    if verb == "STATS":
        if args:
            return ["ERR SYNTAX"]
        return [analytics.stats_line(st)]
    if verb == "DIRS":
        if args:
            return ["ERR SYNTAX"]
        return analytics.dirs_lines(st)
    return ["ERR SYNTAX"]


def run(stream):
    st = store.Store()
    hist = history.History()
    for raw in stream:
        verb, args = parser.classify(raw)
        if verb == "":
            continue
        if verb == "QUIT":
            break
        lines = dispatch(verb, args, st, hist)
        for line in lines:
            print(line)
    return 0


def main():
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
