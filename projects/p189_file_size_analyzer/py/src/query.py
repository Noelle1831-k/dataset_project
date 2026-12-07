"""Filtering, range scans and single-record lookups."""

import parser
import ranking


def cmd_get(store, args):
    if len(args) < 1:
        return ["ERR MISSING_ARG"]
    if len(args) > 1:
        return ["ERR BAD_ARG"]
    fid = args[0]
    if not parser.valid_id(fid):
        return ["ERR BAD_ARG"]
    record = store.get(fid)
    if record is None:
        return ["ERR NO_ID"]
    return ["OK %s %d %s" % (record["id"], record["size"], record["path"])]


def cmd_list(store, args):
    if len(args) < 2:
        return ["ERR MISSING_ARG"]
    if len(args) > 2:
        return ["ERR BAD_ARG"]
    low = parser.parse_size(args[0])
    high = parser.parse_size(args[1])
    if low is None or high is None:
        return ["ERR BAD_ARG"]
    if low > high:
        return ["ERR BAD_RANGE"]
    matched = []
    for record in store.all_records():
        if low <= record["size"] <= high:
            matched.append(record)
    ordered = ranking.sort_records(matched)
    lines = ["OK %d" % len(ordered)]
    for record in ordered:
        lines.append("%s %d %s" % (record["id"], record["size"], record["path"]))
    return lines


def cmd_top(store, args):
    if len(args) < 1:
        return ["ERR MISSING_ARG"]
    if len(args) > 1:
        return ["ERR BAD_ARG"]
    limit = parser.parse_count(args[0])
    if limit is None:
        return ["ERR BAD_ARG"]
    return ranking.top_lines(store, limit)
