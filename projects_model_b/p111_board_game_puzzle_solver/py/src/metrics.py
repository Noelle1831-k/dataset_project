"""Integer-only evaluation metrics and canonical protocol formatters."""
from domain import STAGED, PLAYED


def coverage_basis_points(played, cells):
    """Floor board coverage on a 0..10000 basis-point scale."""
    if cells <= 0:
        return 0
    return (played * 10000) // cells


def evaluate_state(engine):
    """Compute score progress and coverage without floating-point math."""
    coverage = coverage_basis_points(engine.registry.played_count(),
                                     engine.rows * engine.cols)
    if engine.goal == 0:
        progress = 10000
    elif engine.score <= 0:
        progress = 0
    else:
        progress = min(10000, (engine.score * 10000) // engine.goal)
    goal_met = 1 if engine.score >= engine.goal else 0
    return {
        "score": engine.score,
        "coverage_bp": coverage,
        "progress_bp": progress,
        "budget_used": engine.budget - engine.remaining,
        "moves": engine.moves,
        "goal_met": goal_met,
    }


def format_eval(result):
    """Render the exact EVAL response line."""
    return (f"OK EVAL score={result['score']} "
            f"coverage_bp={result['coverage_bp']} "
            f"progress_bp={result['progress_bp']} "
            f"budget_used={result['budget_used']} "
            f"moves={result['moves']} goal_met={result['goal_met']}")


def median_value(sorted_values):
    """Return the lower-middle integer median for an ordered list."""
    count = len(sorted_values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def percentile_value(sorted_values, percentile):
    """Return a nearest-rank percentile using a non-negative index."""
    count = len(sorted_values)
    if count == 0:
        return 0
    rank = (percentile * count + 99) // 100
    index = max(0, rank - 1)
    if index >= count:
        index = count - 1
    return sorted_values[index]


def stats_state(engine):
    """Compute integer statistics over both staged and played pieces."""
    pieces = engine.registry.pieces()
    values = sorted(piece.value for piece in pieces)
    total = 0
    for value in values:
        total += value
    count = len(values)
    return {
        "pieces": count,
        "staged": engine.registry.status_count(STAGED),
        "played": engine.registry.status_count(PLAYED),
        "mean": total // count if count else 0,
        "median": median_value(values),
        "p90": percentile_value(values, 90),
        "min": values[0] if values else 0,
        "max": values[-1] if values else 0,
        "score": engine.score,
        "coverage_bp": coverage_basis_points(engine.registry.played_count(),
                                             engine.rows * engine.cols),
    }


def format_stats(result):
    """Render the exact STATS response line."""
    return (f"OK STATS pieces={result['pieces']} staged={result['staged']} "
            f"played={result['played']} mean_value={result['mean']} "
            f"median_value={result['median']} p90_value={result['p90']} "
            f"min_value={result['min']} max_value={result['max']} "
            f"score={result['score']} coverage_bp={result['coverage_bp']}")
