"""Predicate filtering, multi-key ranking and bounded top-K selection."""
from domain import score_plan


def score_matches(plan, minimum):
    return score_plan(plan) >= minimum


def filter_plans(plans, sector=None, minimum=0):
    """Keep plans matching an optional sector and an inclusive score floor."""
    selected = []
    for plan in plans:
        if sector is not None and plan.sector != sector:
            continue
        if not score_matches(plan, minimum):
            continue
        selected.append(plan)
    return selected


def sort_plans(plans, mode):
    """Use explicit tie-breakers instead of relying on container order."""
    if mode == "id":
        return sorted(plans, key=lambda plan: plan.pid)
    if mode == "progress":
        return sorted(plans, key=lambda plan: (-plan.progress, plan.pid))
    return sorted(plans, key=lambda plan: (-score_plan(plan), plan.pid))


def top_k(plans, limit):
    """Slice after sorting; a limit above the population is harmless."""
    if limit <= 0:
        return []
    return plans[:limit]


def rank_plans(plans, sector=None, minimum=0, mode="score", limit=100):
    filtered = filter_plans(plans, sector, minimum)
    ordered = sort_plans(filtered, mode)
    return filtered, top_k(ordered, limit)
