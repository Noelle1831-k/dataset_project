"""Integer statistical rollups and canonical output formatters."""
from domain import status_for, tip_for


def plan_totals(plan):
    """Aggregate a plan's sessions into parity-safe integer metrics."""
    total_volume = 0
    total_strain = 0
    for session in plan.sessions:
        total_volume += session.volume
        total_strain += session.strain
    count = len(plan.sessions)
    average = total_strain // count if count > 0 else 0
    return {
        "count": count,
        "volume": total_volume,
        "strain": total_strain,
        "average": average,
    }


def best_session(plan):
    """Select maximum volume, breaking ties by the earliest sequence."""
    best = None
    for session in plan.sessions:
        if best is None or session.volume > best.volume:
            best = session
        elif session.volume == best.volume and session.seq < best.seq:
            best = session
    return best


def render_report(plan):
    """Render the five-line report for one existing plan."""
    totals = plan_totals(plan)
    best = best_session(plan)
    status = status_for(plan)
    lines = [
        f"OK REPORT id={plan.plan_id} sport={plan.sport} goal={plan.goal} "
        f"weeks={plan.weeks} weekly={plan.weekly} sessions={totals['count']} "
        f"capacity={plan.capacity()}",
        f"TOTALS volume={totals['volume']} strain={totals['strain']} "
        f"avg_strain={totals['average']}",
        f"BEST seq={best.seq if best else 0} volume={best.volume if best else 0} "
        f"strain={best.strain if best else 0}",
        f"STATUS {status}",
        f"TIP {tip_for(plan)}",
    ]
    return lines


def render_rank(sport, metric, entries):
    """Format a sorted leaderboard from (plan, value) pairs."""
    lines = [f"OK RANK sport={sport} metric={metric} count={len(entries)}"]
    for position, (plan, value) in enumerate(entries, start=1):
        lines.append(f"RANK pos={position} id={plan.plan_id} value={value}")
    return lines
