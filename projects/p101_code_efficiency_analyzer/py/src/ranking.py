"""Integer efficiency scoring, growth-band classification and ranking."""

import parser


def work_per_element(record):
    """Operations scaled per 1000 input elements, floored."""
    return (record.ops * 1000) // record.n


def space_per_element(record):
    return (record.space * 1000) // record.n


def time_points(record):
    return 10000 - min(10000, work_per_element(record))


def space_points(record):
    return 10000 - min(10000, space_per_element(record))


def score_of(record):
    return (time_points(record) * 6 + space_points(record) * 4) // 10


def grade_of(record):
    score = score_of(record)
    if score >= 8500:
        return "A"
    if score >= 7000:
        return "B"
    if score >= 5000:
        return "C"
    if score >= 2500:
        return "D"
    return "E"


def band_of(record):
    n = record.n
    ops = record.ops
    if ops <= n + 8:
        return "CONST"
    if ops <= 4 * n + 16:
        return "LINEAR"
    if ops <= 64 * n + 64:
        return "NLOGN"
    if ops <= n * n:
        return "QUADRATIC"
    return "EXPONENTIAL"


def metric_value(record, field):
    if field == "score":
        return score_of(record)
    return record.get(field)


def cmd_rank(table, args):
    if len(args) < 1 or len(args) > 2:
        print("ERR SYNTAX")
        return
    k = parser.parse_int(args[0])
    if k is None or k <= 0:
        print("ERR RANGE")
        return
    field = "score"
    if len(args) == 2:
        field = args[1]
        if field != "score" and parser.field_of(field) is None:
            print("ERR ARG")
            return
    items = list(table.items)
    items.sort(key=lambda rec: (-metric_value(rec, field), rec.ops, rec.rid))
    take = min(k, len(items))
    print("RANK %d" % take)
    pos = 0
    while pos < take:
        record = items[pos]
        print("R %d %s %d %d %s" % (
            pos + 1,
            record.rid,
            metric_value(record, field),
            score_of(record),
            grade_of(record),
        ))
        pos += 1
