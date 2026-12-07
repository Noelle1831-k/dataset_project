"""Deterministic rankings: reviewer assignment and developer leaderboard."""

import parser as ps
from parser import expect


def handle_review(store, tokens):
    if not expect(tokens, 2):
        return "ERR SYNTAX"
    fid = tokens[1]
    if not ps.valid_id(fid):
        return "ERR ARG"
    item = store.code(fid)
    if item is None:
        return "ERR NOTFOUND"
    pool = []
    for dev in store.devs.values():
        if dev.did == item.owner:
            continue
        if item.lock is not None and dev.did == item.lock:
            continue
        pool.append((-dev.skill, store.lock_load(dev.did), dev.did))
    pool.sort()
    if not pool:
        return "ERR NOCAND"
    first = pool[0][2]
    second = pool[1][2] if len(pool) > 1 else "-"
    return "REVIEW {} {} {}".format(fid, first, second)


def handle_top(store, tokens):
    if not expect(tokens, 2):
        return "ERR SYNTAX"
    limit = ps.in_range(tokens[1], 1, 50)
    if limit is None:
        return "ERR ARG"
    ranked = sorted(store.devs.values(), key=lambda d: (-d.commits, -d.lines_changed, d.did))
    shown = ranked[:limit]
    lines = ["TOP {}".format(len(shown))]
    rank = 0
    for dev in shown:
        rank += 1
        lines.append("T {} {} {} {} {}".format(rank, dev.did, dev.commits, dev.lines_changed, dev.skill))
    return "\n".join(lines)
