"""Deterministic multi-key top-K ranking."""

from parser import parse_int

METRICS = ("steps", "sleep", "calories", "stress", "score")


def metric_value(record, metric):
    if metric == "score":
        return record.score()
    return getattr(record, metric)


def rank_rows(records, limit, metric):
    rows = list(records)
    rows.sort(key=lambda item: (-metric_value(item, metric), item.id))
    chosen = rows[:limit]
    lines = ["RANK %d" % len(chosen)]
    pos = 1
    for record in chosen:
        lines.append("TOP %d %d %d" % (
            pos, record.id, metric_value(record, metric)))
        pos += 1
    return lines


def cmd_rank(state, args):
    if len(args) != 2:
        return ["ERR ARG"]
    limit = parse_int(args[0])
    if limit is None or limit < 1 or limit > 1000000000:
        return ["ERR ARG"]
    metric = args[1]
    if metric not in METRICS:
        return ["ERR ARG"]
    return rank_rows(state.all_records(), limit, metric)
