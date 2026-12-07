"""Deterministic multi-key ranking of live enemies."""

from parser import parse_range, token_upper
from store import MAX_ENEMIES


def rank_key(enemy):
    return (-enemy["threat"], enemy["hp"], enemy["id"])


def collect_live(state):
    live = []
    for enemy in state["enemies"]:
        if enemy["alive"]:
            live.append(enemy)
    return live


def order_live(state):
    live = collect_live(state)
    live.sort(key=rank_key)
    return live


def cmd_rank(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    ok, k = parse_range(args[0], 1, MAX_ENEMIES)
    if not ok:
        return "ERR ARG_RANGE"
    ordered = order_live(state)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    lines = ["OK RANK count=%d" % limit]
    pos = 0
    while pos < limit:
        enemy = ordered[pos]
        lines.append("R %d %s %s %d %d" % (
            pos + 1, enemy["id"], enemy["etype"], enemy["threat"], enemy["hp"]))
        pos += 1
    return "\n".join(lines)
