"""Integer-only statistical rollups and canonical report formatting."""


def _median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _percentile90(values):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def build_report(tasks):
    """Compute and format all productivity counters in one pass."""
    total = len(tasks)
    pending = sum(1 for task in tasks if task.status == "PENDING")
    active = sum(1 for task in tasks if task.status == "ACTIVE")
    done = sum(1 for task in tasks if task.status == "DONE")
    scheduled = sum(1 for task in tasks if task.is_scheduled())
    sched_minutes = sum(task.duration for task in tasks if task.is_scheduled())
    priorities = [task.priority for task in tasks]
    durations = [task.duration for task in tasks]
    completion_bp = done * 10000 // total if total else 0
    utilization_bp = sched_minutes * 10000 // 1440
    mean_priority = sum(priorities) // total if total else 0
    mean_duration = sum(durations) // total if total else 0
    median_priority = _median(priorities)
    p90_priority = _percentile90(priorities)
    return (
        "REPORT total=%d pending=%d active=%d done=%d scheduled=%d sched_minutes=%d "
        "completion_bp=%d median_priority=%d mean_priority=%d p90_priority=%d "
        "mean_duration=%d utilization_bp=%d"
        % (
            total,
            pending,
            active,
            done,
            scheduled,
            sched_minutes,
            completion_bp,
            median_priority,
            mean_priority,
            p90_priority,
            mean_duration,
            utilization_bp,
        )
    )
