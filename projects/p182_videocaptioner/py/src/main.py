"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, cmd, rest):
    if cmd == "VIDEO":
        return mutations.handle_video(st, rest)
    if cmd == "CAP":
        return mutations.handle_cap(st, rest)
    if cmd == "DROP":
        return mutations.handle_drop(st, rest)
    if cmd == "STYLE":
        return mutations.handle_style(st, rest)
    if cmd == "LIST":
        return query.handle_list(st, rest)
    if cmd == "FIND":
        return query.handle_find(st, rest)
    if cmd == "RANK":
        return ranking.handle_rank(st, rest)
    if cmd == "STATS":
        return analytics.handle_stats(st, rest)
    if cmd == "EXPORT":
        return analytics.handle_export(st, rest)
    if cmd == "UNDO":
        return history.handle_undo(st)
    return ["ERR CMD"]


def main():
    st = store.new_store()
    for raw in sys.stdin:
        line = raw.strip()
        if parser.is_blank(line):
            continue
        head = line.split(None, 1)
        cmd = head[0].upper()
        if cmd == "QUIT":
            break
        rest = head[1] if len(head) > 1 else ""
        for out in dispatch(st, cmd, rest):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
