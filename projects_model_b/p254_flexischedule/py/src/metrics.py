"""Integer statistical rollups and canonical output formatters."""

from domain import DAY_MINUTES


def render_task(task):
    """One canonical FILTER record."""
    slot = "NONE" if task.slot_start < 0 else "%d-%d" % (task.slot_start, task.slot_end)
    return "TASK id=%d title=%s priority=%d duration=%d category=%s status=%s slot=%s slack=%d" % (
        task.id, task.title, task.priority, task.duration, task.category,
        task.status, slot, task.slack)


def render_rank(position, task, metric, value):
    """One canonical LEADERBOARD row."""
    return "RANK pos=%d id=%d title=%s metric=%s value=%d" % (
        position, task.id, task.title, metric, value)


def _percentile(values, numerator, denominator):
    """Nearest-rank percentile using non-negative integer arithmetic."""
    count = len(values)
    rank = max(1, (numerator * count + denominator - 1) // denominator)
    return values[min(count - 1, rank - 1)]


def report(tasks):
    """Compute counts, utilization, priority average and duration distribution."""
    total = len(tasks)
    active = [task for task in tasks if task.status == "ACTIVE"]
    done_count = total - len(active)
    occupied = sum(task.duration for task in active)
    util_bp = occupied * 10000 // DAY_MINUTES
    avg_priority_bp = sum(task.priority for task in tasks) * 2000 // total if total else 0
    durations = sorted(task.duration for task in tasks)
    median = durations[(total - 1) // 2] if total else 0
    p90 = _percentile(durations, 9, 10) if total else 0
    starts = [task.slot_start for task in active if task.slot_start >= 0]
    earliest = min(starts) if starts else "NONE"
    latest = max(starts) if starts else "NONE"
    return ("REPORT total=%d active=%d done=%d util_bp=%d avg_priority_bp=%d "
            "median_duration=%d p90_duration=%d earliest=%s latest=%s" % (
                total, len(active), done_count, util_bp, avg_priority_bp,
                median, p90, earliest, latest))
