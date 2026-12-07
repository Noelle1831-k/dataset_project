"""Predicate selection, multi-key ordering and top-K leaderboards."""

from metrics import accuracy_bp

SORT_KEYS = ("pts", "goals", "shots", "acc")


def match_totals(match):
    """Combined two-sided totals used for ranking one fixture."""
    goals = match.stats["home"]["goals"] + match.stats["away"]["goals"]
    shots = match.stats["home"]["shots"] + match.stats["away"]["shots"]
    passes = match.stats["home"]["passes"] + match.stats["away"]["passes"]
    completed = match.stats["home"]["completed"] + match.stats["away"]["completed"]
    if passes == 0:
        acc = 0
    else:
        acc = completed * 10000 // passes
    points = match.score["home"] + match.score["away"]
    return {
        "pts": points,
        "goals": goals,
        "shots": shots,
        "acc": acc,
    }


def metric_value(match, sort_key):
    """Read one validated ranking metric."""
    return match_totals(match)[sort_key]


def rank_matches(matches, sort_key, limit):
    """Deterministic multi-key sort: metric desc, goals desc, id asc."""
    ordered = sorted(
        matches,
        key=lambda item: (
            -metric_value(item, sort_key),
            -item.stats["home"]["goals"] - item.stats["away"]["goals"],
            item.mid,
        ),
    )
    return ordered[:limit]


def scan_side(matches, side, minimum_shots):
    """Predicate scan used by diagnostic queries."""
    picked = []
    for match in matches:
        if match.stats[side]["shots"] >= minimum_shots:
            picked.append(match)
    return picked


def leaderboard_lines(matches, sort_key, limit):
    """Header plus canonical RANK rows for the selected fixtures."""
    chosen = rank_matches(matches, sort_key, limit)
    lines = ["LEADERBOARD n=%d sort=%s" % (len(chosen), sort_key)]
    rank = 0
    for match in chosen:
        rank += 1
        totals = match_totals(match)
        lines.append(
            "RANK %d %s pts=%d goals=%d shots=%d acc=%d" % (
                rank, match.mid, totals["pts"], totals["goals"],
                totals["shots"], totals["acc"],
            )
        )
    return lines


def accuracy_of(match, side):
    """Expose accuracy for callers that already hold a side token."""
    return accuracy_bp(match.stats[side])
