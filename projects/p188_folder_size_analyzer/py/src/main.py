"""Command router and stdin to stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def render_stat(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    fid = parser.parse_id(args[0])
    if fid is None:
        return ["ERR ARG"]
    report = query.stat_report(state, fid)
    if report is None:
        return ["ERR NOT_FOUND"]
    line = "OK %d %s %d %d %d %d %d %d %d" % (
        report["id"],
        report["path"],
        report["own"],
        report["files"],
        report["total"],
        report["total_files"],
        report["depth"],
        report["children"],
        report["descendants"],
    )
    return [line]


def render_top(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    count = parser.parse_int(args[0])
    if count is None or count <= 0:
        return ["ERR ARG"]
    rows = ranking.top_k(state, count)
    lines = ["OK %d" % len(rows)]
    for row in rows:
        lines.append("%d %s %d %d" % (row[0]["id"], row[3], row[1], row[2]))
    return lines


def render_range(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    low = parser.parse_nonneg(args[0])
    high = parser.parse_nonneg(args[1])
    if low is None or high is None:
        return ["ERR ARG"]
    if low > high:
        return ["ERR RANGE"]
    rows = query.range_scan(state, low, high)
    lines = ["OK %d" % len(rows)]
    for folder, path in rows:
        lines.append("%d %s %d %d" % (folder["id"], path, folder["size"], folder["files"]))
    return lines


def dispatch(state, tokens):
    command = parser.command_of(tokens)
    args = tokens[1:]
    if command == "ADD":
        return mutations.do_add(state, args)
    if command == "UPD":
        return mutations.do_update(state, args)
    if command == "DEL":
        return mutations.do_delete(state, args)
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return history.undo(state)
    if command == "STAT":
        return render_stat(state, args)
    if command == "TOP":
        return render_top(state, args)
    if command == "RANGE":
        return render_range(state, args)
    if command == "AGG":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return analytics.format_agg(state)
    return ["ERR CMD"]


def main():
    state = store.new_state()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if parser.command_of(tokens) == "QUIT":
            break
        for out in dispatch(state, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
