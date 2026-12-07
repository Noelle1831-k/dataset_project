"""Aggregate progress statistics with integer-only arithmetic."""

import parser
import query

ELITE_SCORE = 800


def safe_den(value):
    """Never divide by zero and never divide a negative number."""
    return value if value > 0 else 1


def mean_of(total, n):
    if n <= 0:
        return 0
    return total // n


def median_of(scores, n):
    """Floor median; the caller supplies an already sorted list."""
    if n <= 0:
        return 0
    if n % 2 == 1:
        return scores[n // 2]
    left = scores[n // 2 - 1]
    right = scores[n // 2]
    return (left + right) // 2


def summarize(entries):
    """Single pass accumulation of every reported aggregate."""
    n = len(entries)
    total_min = 0
    total_score = 0
    best = 0
    elite = 0
    scores = []
    for entry in entries:
        total_min += entry.minutes
        total_score += entry.score
        scores.append(entry.score)
        if entry.score > best:
            best = entry.score
        if entry.score >= ELITE_SCORE:
            elite += 1
    scores.sort()
    return {
        "n": n,
        "min_total": total_min,
        "score_total": total_score,
        "mean_score": mean_of(total_score, n),
        "median_score": median_of(scores, n),
        "best_score": best,
        "elite": elite,
        "eff": (total_score * 1000) // safe_den(total_min),
    }


def stats_command(tracker, tokens):
    """STATS sport -> one deterministic aggregate line."""
    sport = parser.parse_word(tokens[1], "ERR SPORT", 12, False)
    agg = summarize(query.filter_by_sport(tracker, sport))
    return ("STATS %s n=%d min_total=%d score_total=%d mean_score=%d "
            "median_score=%d best_score=%d elite=%d eff=%d") % (
        sport, agg["n"], agg["min_total"], agg["score_total"],
        agg["mean_score"], agg["median_score"], agg["best_score"],
        agg["elite"], agg["eff"])
