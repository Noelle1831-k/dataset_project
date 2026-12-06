"""Deterministic efficiency scoring and multi-key top-K ranking."""

import query
import store

DONE_BONUS = 400
LATE_PENALTY = 400
SCORE_UNIT = 5


def score_of(proj):
    """Integer efficiency score: progress weighted by priority plus status shift."""
    score = (proj["progress"] * proj["priority"]) // SCORE_UNIT
    if proj["status"] == store.STATUS_DONE:
        score += DONE_BONUS
    elif proj["status"] == store.STATUS_LATE:
        score -= LATE_PENALTY
    if score < 0:
        score = 0
    return score


def ranked_rows(state):
    """Sort by score desc, progress desc, identifier asc."""
    rows = query.live_projects(state)
    ordered = sorted(rows, key=lambda proj: (-score_of(proj), -proj["progress"], proj["id"]))
    return ordered


def top_k(state, limit):
    """Slice the ranking to at most `limit` rows; limit 0 means everything."""
    ordered = ranked_rows(state)
    if limit <= 0:
        return ordered
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def best_row(state):
    """Highest ranked project, or None for an empty portfolio."""
    ordered = ranked_rows(state)
    if len(ordered) == 0:
        return None
    return ordered[0]
