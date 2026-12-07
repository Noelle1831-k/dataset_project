"""Deterministic top-K ranking of still-active threats."""

from parser import parse_int


def rank_key(alert):
    return (-alert.score, alert.aid)


def apply_top(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_int(args[0])
    if limit is None:
        return ["ERR ARG"]
    if limit < 1 or limit > 1000:
        return ["ERR RANGE"]
    pool = store.active_alerts()
    pool.sort(key=rank_key)
    if limit > len(pool):
        limit = len(pool)
    lines = ["TOP " + str(limit)]
    rank = 0
    for alert in pool:
        if rank >= limit:
            break
        rank += 1
        lines.append("RANK %d %s %d" % (rank, alert.aid, alert.score))
    return lines
