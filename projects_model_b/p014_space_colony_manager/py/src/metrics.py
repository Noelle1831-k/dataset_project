"""Statistical rollups and canonical REPORT rendering."""
from domain import MAX_LEVEL


def top_structure(items):
    """Pick the highest-level structure, breaking ties by lower id."""
    best = None
    for item in items:
        if best is None or item.level > best.level:
            best = item
        elif item.level == best.level and item.id < best.id:
            best = item
    return best


def compute_metrics(state, registry, journal):
    """Build the integer-only metrics block used by REPORT."""
    items = registry.items
    count = len(items)
    total_levels = 0
    for item in items:
        total_levels += item.level
    avg_bp = total_levels * 10000 // count if count else 0
    top = top_structure(items)
    return {
        "count": count,
        "total_levels": total_levels,
        "avg_level_bp": avg_bp,
        "built": state.built,
        "upgraded": state.upgraded,
        "rollbacks": state.rollbacks,
        "alerts": state.alerts,
        "shortages": state.shortages,
        "overcrowded": state.overcrowded,
        "top": top.label() if top is not None else "-",
        "history": len(journal.events),
    }


def render_report(state, registry, journal):
    """Produce the stable multi-line report block."""
    data = compute_metrics(state, registry, journal)
    lines = [
        "COLONY name=%s planet=%s turn=%d" %
        (state.name, state.planet, state.turn),
        "RES credits=%d alloy=%d food=%d research=%d" %
        (state.credits, state.alloy, state.food, state.research),
        "POP population=%d capacity=%d morale=%d food_need=%d" %
        (state.pop, registry.capacity(), state.morale, (state.pop + 4) // 5),
        "METRICS structures=%d total_levels=%d avg_level_bp=%d built=%d "
        "upgraded=%d rollbacks=%d alerts=%d shortages=%d overcrowded=%d "
        "top=%s" %
        (data["count"], data["total_levels"], data["avg_level_bp"],
         data["built"], data["upgraded"], data["rollbacks"],
         data["alerts"], data["shortages"], data["overcrowded"],
         data["top"]),
        "HISTORY count=%d" % data["history"],
    ]
    for event in journal.recent(3):
        lines.append("EVENT seq=%d turn=%d action=%s detail=%s" %
                     (event["seq"], event["turn"], event["action"],
                      event["detail"]))
    return lines
