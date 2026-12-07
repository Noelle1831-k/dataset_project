"""Top-K ranking over active findings (risk desc, obs desc, id asc)."""

from parser import parse_bounded, valid_kind


def do_top(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARGS"]
    limit = parse_bounded(args[0], 1, 100)
    if limit is None:
        return ["ERR BAD_K"]
    kind = None
    if len(args) == 2:
        if not valid_kind(args[1]):
            return ["ERR BAD_KIND"]
        kind = args[1]
    rows = store.active()
    if kind is not None:
        rows = [item for item in rows if item.kind == kind]
    rows.sort(key=lambda item: (-item.risk, -item.obs, item.id))
    if len(rows) > limit:
        rows = rows[:limit]
    lines = ["OK TOP %d" % len(rows)]
    rank = 1
    for item in rows:
        lines.append("%d %s %s %d %d" % (
            rank, item.id, item.kind, item.risk, item.obs))
        rank += 1
    return lines
