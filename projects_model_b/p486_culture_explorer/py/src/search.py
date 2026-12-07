"""Predicate filtering, deterministic sorting, and leaderboards."""
from lexer import parse_int
from domain import medium_ok, MIN_SCORE, MAX_SCORE

def _score_key(item):
    return (-item.score, item.id)

def filter_items(registry, args):
    """Apply medium, culture, and minimum-score predicates."""
    if len(args) != 3:
        return ["ERR BAD_ARG"]
    medium, culture, token = args
    threshold = parse_int(token, MIN_SCORE, MAX_SCORE)
    if threshold is None or (medium != "*" and not medium_ok(medium)):
        return ["ERR BAD_ARG"]
    found = []
    for item in registry.all_items():
        if medium != "*" and item.medium != medium:
            continue
        if culture != "*" and item.culture != culture:
            continue
        if item.score < threshold:
            continue
        found.append(item)
    if not found:
        return ["EMPTY"]
    found.sort(key=_score_key)
    return [item.line() for item in found]

def leaderboard(registry, args):
    """Return the top K by score, year ascending, then id."""
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    limit = parse_int(args[0], 1, 100)
    if limit is None:
        return ["ERR BAD_ARG"]
    ranked = registry.all_items()
    if not ranked:
        return ["EMPTY"]
    ranked.sort(key=lambda item: (-item.score, item.year, item.id))
    lines = []
    for index in range(min(limit, len(ranked))):
        item = ranked[index]
        lines.append("RANK {}|{}|{}".format(index + 1, item.id, item.score))
    return lines
