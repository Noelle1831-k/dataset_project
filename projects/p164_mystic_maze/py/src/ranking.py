"""Deterministic multi-key hero ranking with explicit tie-breaking."""

import parser
import query


def hero_key(hero):
    return (-hero["score"], -hero["hp"], hero["id"])


def order_heroes(state):
    ranked = query.rank_candidates(state)
    ordered = list(ranked)
    ordered.sort(key=hero_key)
    return ordered


def cmd_rank(state, hist, args):
    if not parser.arity_ok(args, 1):
        return ["ERR SYNTAX"]
    limit = parser.int_arg(args, 0)
    if limit is None:
        return ["ERR INT"]
    if limit < 1 or limit > parser.MAX_HEROES:
        return ["ERR RANGE"]
    ordered = order_heroes(state)
    if len(ordered) == 0:
        return ["RANK_EMPTY"]
    lines = []
    shown = 0
    for hero in ordered:
        if shown >= limit:
            break
        shown += 1
        lines.append("RANK %d %d score=%d hp=%d alive=%d"
                     % (shown, hero["id"], hero["score"], hero["hp"], hero["alive"]))
    return lines
