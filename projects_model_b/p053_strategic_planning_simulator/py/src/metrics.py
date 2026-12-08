"""Integer statistical rollups and canonical score/state formatters."""
from domain import grade_for, plan_status, ratio_bp, score_plan


def median(values):
    """Return a floor integer median, including the even-count midpoint."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile with a one-based rank and zero for empty data."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    if rank < 1:
        rank = 1
    return ordered[rank - 1]


def score_rollup(plans):
    values = [score_plan(plan) for plan in plans]
    if not values:
        return 0, 0, 0
    mean = sum(values) // len(values)
    return mean, median(values), percentile(values, 90)


def render_score(plan):
    """Format one EVAL detail row in a fixed key order."""
    score = score_plan(plan)
    return (f"SCORE id={plan.pid} score={score} grade={grade_for(score)} "
            f"status={plan_status(plan)} ratio_bp={ratio_bp(plan)}")


def render_state(plan):
    """Format one STATE detail row in a fixed key order."""
    return (f"PLAN id={plan.pid} sector={plan.sector} priority={plan.priority} "
            f"cost={plan.cost} progress={plan.progress} spent={plan.spent} "
            f"status={plan_status(plan)}")
