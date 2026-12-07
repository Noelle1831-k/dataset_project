"""Predicate filters, multi-key ordering and top-K leaderboard scans."""
from domain import edges, model_probabilities, STATUSES


def top_edge(match):
    return max(edges(match))


def top_probability(match):
    return max(model_probabilities(match))


def sort_key(match, mode):
    """Build a deterministic descending score with an ID ascending tie-break."""
    if mode == "prob":
        return (-top_probability(match), match.match_id)
    if mode == "edge":
        return (-top_edge(match), match.match_id)
    return (match.match_id,)


def filter_records(matches, league=None, status=None, sort="id", limit=64):
    """Apply exact-match predicates, then order and trim the result."""
    selected = []
    for match in matches:
        if league is not None and match.league != league:
            continue
        if status is not None and match.status != status:
            continue
        selected.append(match)
    selected.sort(key=lambda match: sort_key(match, sort))
    return selected[:limit]


def leaderboard(matches, league=None, k=5):
    """Return the strongest positive-or-negative edge picks by multi-key order."""
    selected = []
    for match in matches:
        if league is not None and match.league != league:
            continue
        selected.append(match)
    selected.sort(key=lambda item: (-top_edge(item), -top_probability(item), item.match_id))
    return selected[:k]


def valid_status(value):
    return value in STATUSES
