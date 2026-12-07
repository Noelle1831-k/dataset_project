"""Deterministic multi-key ranking with explicit tie-breaking."""

from parser import parse_ranged

MAX_RANK = 500


def rank_key(unit):
    """Kills descending, then hp descending, then identifier ascending."""
    return (-unit.kills, -unit.hp, unit.uid)


def sort_ranked(arena):
    return sorted(arena.order, key=rank_key)


def cmd_rank(arena, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ok, limit = parse_ranged(tokens[1], 1, MAX_RANK)
    if not ok:
        return ["ERR ARG"]
    ranked = sort_ranked(arena)
    count = len(ranked)
    if limit < count:
        count = limit
    lines = ["OK RANK " + str(count)]
    position = 0
    while position < count:
        unit = ranked[position]
        lines.append(str(position + 1) + " " + unit.uid + " " + str(unit.kills)
                     + " " + str(unit.hp) + " " + str(unit.atk))
        position += 1
    return lines
