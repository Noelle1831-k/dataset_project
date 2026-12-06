"""Deterministic category ranking with explicit tie-breaking."""

from parser import parse_count
from query import spend_by_category

RANK_LIMIT = 50


def ranked_categories(store):
    """Sort category totals by descending spend then ascending name."""
    totals = spend_by_category(store)
    ranked = list(totals.items())
    ranked.sort(key=lambda pair: (-pair[1], pair[0]))
    return ranked


def cmd_rank(store, args):
    """Emit the top-k spending categories."""
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    limit = parse_count(args[0], 1, RANK_LIMIT)
    if limit is None:
        return ["ERR K"]
    ranked = ranked_categories(store)
    take = limit
    if take > len(ranked):
        take = len(ranked)
    lines = ["RANK " + str(take)]
    index = 0
    while index < take:
        cat, total = ranked[index]
        lines.append("R " + str(index + 1) + " " + cat + " " + str(total))
        index += 1
    return lines
