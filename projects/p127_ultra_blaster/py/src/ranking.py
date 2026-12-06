"""Deterministic multi-key ranking of live enemy threats."""

import parser
import store

RANK_MAX = 50


def threat(enemy):
    return 2 * enemy["hp"] + enemy["value"]


def better(left, right):
    left_threat = threat(left)
    right_threat = threat(right)
    if left_threat != right_threat:
        return left_threat > right_threat
    return left["id"] < right["id"]


def order(enemies):
    ranked = []
    for enemy in enemies:
        pos = len(ranked)
        ranked.append(enemy)
        while pos > 0 and better(ranked[pos], ranked[pos - 1]):
            swap = ranked[pos]
            ranked[pos] = ranked[pos - 1]
            ranked[pos - 1] = swap
            pos -= 1
    return ranked


def op_rank(state, args):
    if state["width"] == 0:
        return parser.fail("NO_INIT")
    if len(args) != 1:
        return parser.fail("ARGS")
    limit = parser.bounded_uint(args[0], 0, RANK_MAX)
    if limit is None:
        return parser.fail("DOMAIN")
    ranked = order(store.alive_enemies(state))
    shown = ranked[:limit]
    lines = ["RANK {}".format(len(shown))]
    index = 0
    while index < len(shown):
        enemy = shown[index]
        lines.append("R {} {} {}".format(index + 1, enemy["id"], threat(enemy)))
        index += 1
    return "\n".join(lines)
