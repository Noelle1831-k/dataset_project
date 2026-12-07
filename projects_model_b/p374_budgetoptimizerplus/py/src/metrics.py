"""Integer statistical rollups and canonical report formatting."""
from ops import envelope_state


def percentile(values, percent):
    """Nearest-rank percentile using only non-negative integer operations."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def calculate(registry, user):
    spends = [user["spends"].get(cat, 0) for cat in user["budgets"]]
    total = registry.total_spent(user)
    total_limit = registry.total_limit(user)
    target = user["income"] * user["savings"] // 10_000
    if total_limit > 0:
        utilization = total * 10_000 // total_limit
    else:
        utilization = 10_000 if total > 0 else 0
    mean = sum(spends) // len(spends) if spends else 0
    median = percentile(spends, 50)
    p95 = percentile(spends, 95)
    over = sum(1 for cat in user["budgets"]
               if user["spends"].get(cat, 0) > user["budgets"][cat])
    allocation = total * 10_000 // user["income"]
    if total > user["income"]:
        status = "DEFICIT"
    elif allocation >= 9_000:
        status = "CRITICAL"
    elif allocation >= 7_000:
        status = "WATCH"
    else:
        status = "HEALTHY"
    return {
        "income": user["income"], "spent": total,
        "remaining": user["income"] - total, "target": target,
        "utilization": utilization, "mean": mean, "median": median,
        "p95": p95, "over": over, "status": status,
    }


def render_report(uid, data):
    return ("REPORT id={} income={} spent={} remaining={} target={} util={} "
            "mean={} median={} p95={} over={} status={}").format(
                uid, data["income"], data["spent"], data["remaining"],
                data["target"], data["utilization"], data["mean"],
                data["median"], data["p95"], data["over"], data["status"])


def budget_state(limit, spent):
    return envelope_state(spent, limit)
