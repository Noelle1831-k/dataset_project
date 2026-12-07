"""Integer statistics, status policy, and canonical output formatters."""
from domain import (SLOTS, days_label, is_scheduled, scheduled_count,
                    status_for)


def lower_median(values):
    """Return the lower median without floating-point arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def routine_stats(routine):
    """Compute the full deterministic metric bundle for one routine."""
    logged_values = [value for value in routine.logs if value >= 0]
    logged = len(logged_values)
    total = sum(logged_values)
    mean = total // logged if logged else 0
    median = lower_median(logged_values)
    scheduled = scheduled_count(routine.days_mask)
    met = 0
    streak = 0
    current = 0
    for slot in range(SLOTS):
        if not is_scheduled(routine.days_mask, slot):
            continue
        value = routine.logs[slot]
        if value >= 0 and value >= routine.target:
            met += 1
            current += 1
            if current > streak:
                streak = current
        else:
            current = 0
    adherence = met * 10000 // scheduled if scheduled else 0
    score = adherence + routine.priority * 100 + streak * 50
    return {
        "id": routine.id,
        "name": routine.name,
        "target": routine.target,
        "priority": routine.priority,
        "days": days_label(routine.days_mask),
        "logged": logged,
        "total": total,
        "mean": mean,
        "median": median,
        "met": met,
        "scheduled": scheduled,
        "adherence": adherence,
        "streak": streak,
        "status": status_for(logged, adherence),
        "score": score,
    }


def metric_value(stats, metric):
    """Resolve the public metric name to its canonical statistic."""
    if metric == "minutes":
        return stats["total"]
    return stats[metric]


def format_report(stats):
    """Render one report as a stable key=value protocol line."""
    return ("REPORT id={id} name={name} target={target} priority={priority} "
            "days={days} logged={logged} total={total} mean={mean} "
            "median={median} met={met} scheduled={scheduled} "
            "adherence={adherence} streak={streak} status={status} "
            "score={score}").format(**stats)


def format_board_header(metric, count):
    """Render the leaderboard preamble."""
    return "LEADERBOARD metric={} count={}".format(metric, count)


def format_rank(rank, stats, metric):
    """Render one ranked row with its primary value exposed."""
    value = metric_value(stats, metric)
    return ("RANK rank={} id={} metric={} value={} adherence={} "
            "streak={} total={} priority={}").format(
                rank, stats["id"], metric, value, stats["adherence"],
                stats["streak"], stats["total"], stats["priority"])
