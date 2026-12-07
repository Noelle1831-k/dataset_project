"""Integer-only statistical rollups and report line formatting."""


def calculate(event):
    """Compute attendee, plan, length and complexity aggregates."""
    total_minutes = 0
    total_complexity = 0
    for plan in event.plans:  # pragma: no cover - exercised through CLI
        total_minutes += plan.minutes
        total_complexity += plan.complexity
    count = len(event.plans)
    if count == 0:
        complexity_bp = 0
        median_minutes = 0
    else:
        complexity_bp = (total_complexity * 10000) // count
        lengths = sorted(plan.minutes for plan in event.plans)
        median_minutes = lengths[count // 2]
    return {
        "attendees": len(event.attendees),
        "capacity": event.capacity,
        "plans": count,
        "total_minutes": total_minutes,
        "complexity_bp": complexity_bp,
        "median_minutes": median_minutes,
    }


def render_summary(event, summary):
    """Render the canonical one-line report header."""
    return [
        f"REPORT {event.event_id} attendees={summary['attendees']} "
        f"capacity={summary['capacity']} plans={summary['plans']} "
        f"total_minutes={summary['total_minutes']} "
        f"complexity_bp={summary['complexity_bp']} "
        f"median_minutes={summary['median_minutes']}"
    ]
