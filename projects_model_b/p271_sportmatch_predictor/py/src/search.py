"""Predicate filtering, multi-key ordering and top-K leaderboard selection."""
from domain import STATUS_PENDING, STATUS_RESOLVED


def scored_matches(registry):
    """All fixtures that already carry a prediction, in insertion order."""
    rows = []
    for match in registry.all_matches():
        if match.status != STATUS_PENDING:
            rows.append(match)
    return rows


def filter_matches(registry, sport, minimum_home):
    """Sport predicate plus a home-probability floor; sorted by prob desc, id asc."""
    rows = []
    for match in scored_matches(registry):
        if match.sport != sport:
            continue
        if match.p_home < minimum_home:
            continue
        rows.append(match)
    rows.sort(key=lambda item: (-item.p_home, item.mid))
    return rows


def leaderboard(registry, limit):
    """Resolved fixtures ranked by accuracy score desc, then id asc, capped at K."""
    rows = []
    for match in registry.all_matches():
        if match.status == STATUS_RESOLVED:
            rows.append(match)
    rows.sort(key=lambda item: (-item.score, item.mid))
    return rows[:limit]


def best_resolved(registry):
    """Highest-scoring resolved fixture with the same tie-break, or None."""
    best = None
    for match in registry.all_matches():
        if match.status != STATUS_RESOLVED:
            continue
        if best is None or match.score > best.score:
            best = match
        elif match.score == best.score and match.mid < best.mid:
            best = match
    return best
