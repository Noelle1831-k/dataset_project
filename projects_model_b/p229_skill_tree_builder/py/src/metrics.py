"""Integer statistical rollups and canonical output formatting."""

from domain import score_of


def _median(sorted_values):
    count = len(sorted_values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def _p90(sorted_values):
    count = len(sorted_values)
    if count == 0:
        return 0
    index = (9 * count + 9) // 10 - 1
    return sorted_values[index]


def calculate_report(engine):
    """Compute all integer statistics required by the REPORT command."""
    nodes = engine.registry.all_nodes()
    counts = engine.registry.status_counts()
    total = len(nodes)
    spent = engine.registry.spent_points()
    remaining = engine.budget - spent
    costs = sorted(node.cost for node in nodes)
    median = _median(costs)
    outliers = sum(1 for value in costs if value > median * 2)
    tier_sum = sum(node.tier for node in nodes)
    return {
        "nodes": total,
        "maxed": counts["maxed"],
        "learned": counts["learned"],
        "locked": counts["locked"],
        "available": counts["available"],
        "budget": engine.budget,
        "spent": spent,
        "left": remaining,
        "completion_bp": (counts["maxed"] * 10000 // total) if total else 0,
        "avg_tier_bp": (tier_sum * 10000 // total) if total else 0,
        "median_cost": median,
        "p90_cost": _p90(costs),
        "outliers": outliers,
    }


def render_node(node, status, missing):
    """Format one node detail line shared by NODE and FILTER replies."""
    parent = node.prereq if node.prereq is not None else "NONE"
    return (
        f"NODE id={node.skill_id} tier={node.tier} cost={node.cost} "
        f"max={node.max_rank} ranks={node.ranks} status={status} "
        f"prereq={parent} need={missing} score={score_of(node)}"
    )


def render_report(values):
    """Format the REPORT aggregate as a single canonical line."""
    return (
        f"REPORT nodes={values['nodes']} maxed={values['maxed']} "
        f"learned={values['learned']} locked={values['locked']} "
        f"available={values['available']} budget={values['budget']} "
        f"spent={values['spent']} left={values['left']} "
        f"completion_bp={values['completion_bp']} "
        f"avg_tier_bp={values['avg_tier_bp']} median_cost={values['median_cost']} "
        f"p90_cost={values['p90_cost']} outliers={values['outliers']}"
    )
