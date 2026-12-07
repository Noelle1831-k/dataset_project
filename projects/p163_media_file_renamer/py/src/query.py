"""Filtered catalogue listing and size range scans."""

import parser as pr


def parse_bound(token):
    value = pr.parse_int(token)
    if value is None:
        raise pr.CmdError("ARG")
    if value < 0 or value > pr.SIZE_MAX:
        raise pr.CmdError("RANGE")
    return value


def accept(rec, low, high):
    return rec["size"] >= low and rec["size"] <= high


def list_files(store, args):
    pr.arity(args, 3)
    kind = args[0]
    if kind != "ALL" and not pr.valid_kind(kind):
        raise pr.CmdError("KIND")
    low = parse_bound(args[1])
    high = parse_bound(args[2])
    if low > high:
        raise pr.CmdError("RANGE")
    hits = []
    for rec in store.by_kind(kind):
        if not accept(rec, low, high):
            continue
        hits.append(rec)
    lines = ["OK LIST %d" % len(hits)]
    for rec in hits:
        lines.append(
            "FILE %s %s %s %d %d %d"
            % (rec["id"], rec["name"], rec["kind"], rec["dur"], rec["size"], rec["date"])
        )
    return lines
