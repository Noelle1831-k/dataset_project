"""Deterministic multi-key top-K ranking."""

try:
    from . import parser
except ImportError:
    import parser


def rank_records(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    metric = args[0]
    k = parser.parse_int(args[1])
    if metric not in ("score", "name"):
        return ["ERR ARGS"]
    if not parser.in_range(k, 1, 10000):
        return ["ERR VALUE"]
    records = store.all_records()
    if metric == "score":
        records.sort(key=lambda item: (-item["score"], item["name"], item["id"]))
    else:
        records.sort(key=lambda item: (item["name"], -item["score"], item["id"]))
    limit = min(k, len(records))
    lines = []
    for index in range(limit):
        record = records[index]
        lines.append("RANK %d %d %s %d" % (index + 1, record["id"], record["name"], record["score"]))
    lines.append("COUNT %d" % limit)
    return lines
