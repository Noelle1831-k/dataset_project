"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

ERR_CMD = "ERR CMD"
ERR_ARGS = "ERR ARGS"
ERR_RANGE = "ERR RANGE"


def exact_args(parts, count):
    return len(parts) == count


def dispatch(st, hist, parts):
    cmd = parts[0]
    args = parts[1:]
    if cmd == "ADD":
        return mutations.do_add(st, hist, args)
    if cmd == "UPD":
        if not exact_args(args, 4):
            return ERR_ARGS
        return mutations.do_upd(st, hist, args)
    if cmd == "DEL":
        if not exact_args(args, 1):
            return ERR_ARGS
        return mutations.do_del(st, hist, args)
    if cmd == "UNDO":
        if not exact_args(args, 0):
            return ERR_ARGS
        return mutations.do_undo(st, hist, args)
    if cmd == "LIST":
        if not exact_args(args, 2):
            return ERR_ARGS
        err, lo, hi = query.parse_window(args)
        if err is not None:
            return err
        rows = query.range_scan(st, lo, hi)
        lines = ["LIST %d" % len(rows)]
        lines.extend(query.format_rows(rows))
        return "\n".join(lines)
    if cmd == "TOP":
        if not exact_args(args, 1):
            return ERR_ARGS
        k = parser.parse_uint(args[0])
        if k is None:
            return ERR_RANGE
        rows = ranking.top_k(st, k)
        lines = ["TOP %d" % len(rows)]
        for task in rows:
            lines.append("%d %d %d %d %s" % (task.tid, task.prio, task.start, task.dur, task.title))
        return "\n".join(lines)
    if cmd == "PLAN":
        if not exact_args(args, 2):
            return ERR_ARGS
        err, lo, hi = query.parse_window(args)
        if err is not None:
            return err
        rows, total_prio, total_min, count = ranking.plan_window(st, lo, hi)
        lines = ["PLAN %d %d %d" % (total_prio, count, total_min)]
        lines.extend(query.format_rows(rows))
        return "\n".join(lines)
    if cmd == "STATS":
        if not exact_args(args, 0):
            return ERR_ARGS
        return analytics.stats_report(st)
    if cmd == "FIND":
        if len(args) < 1:
            return ERR_ARGS
        rows = query.keyword_scan(st, " ".join(args))
        lines = ["FIND %d" % len(rows)]
        lines.extend(query.format_rows(rows))
        return "\n".join(lines)
    return ERR_CMD


def run(stream):
    st = store.Store()
    hist = history.History()
    for line in stream:
        if parser.is_blank(line):
            continue
        parts = parser.tokenize(line)
        if not parts:
            continue
        if parts[0] == "QUIT":
            break
        print(dispatch(st, hist, parts))


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
