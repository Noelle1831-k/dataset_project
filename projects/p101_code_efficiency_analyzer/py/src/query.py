"""Range scans and record row formatting."""

import parser
import ranking


def format_row(record):
    return "ROW %s %s %d %d %d %d %s %s" % (
        record.rid,
        record.name,
        record.n,
        record.ops,
        record.space,
        ranking.score_of(record),
        ranking.grade_of(record),
        ranking.band_of(record),
    )


def cmd_query(table, args):
    if len(args) != 3:
        print("ERR SYNTAX")
        return
    field = args[0]
    if field != "score" and parser.field_of(field) is None:
        print("ERR ARG")
        return
    low = parser.parse_int(args[1])
    high = parser.parse_int(args[2])
    if low is None or high is None:
        print("ERR ARG")
        return
    if low > high:
        print("ERR RANGE")
        return
    matched = []
    for record in table.ordered():
        value = ranking.metric_value(record, field)
        if value >= low and value <= high:
            matched.append(record)
    print("COUNT %d" % len(matched))
    for record in matched:
        print(format_row(record))
