"""Aggregate workload statistics rendered as fixed protocol lines."""

def median_duration(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2

def basis_points(numerator, denominator):
    if denominator <= 0:
        return 0
    return (numerator * 10000) // denominator

def compute_stats(tasks):
    total = len(tasks)
    pending = 0
    scheduled = 0
    done = 0
    all_duration = 0
    workload = 0
    done_duration = 0
    priority_sum = 0
    late = 0
    durations = []
    for task in tasks:
        all_duration += task.duration
        priority_sum += task.priority
        durations.append(task.duration)
        if task.status == 0:
            pending += 1
            workload += task.duration
        elif task.status == 1:
            scheduled += 1
            workload += task.duration
        else:
            done += 1
            done_duration += task.duration
            if task.finish > task.deadline:
                late += 1
    stats = {
        "total": total,
        "pending": pending,
        "scheduled": scheduled,
        "done": done,
        "duration": all_duration,
        "workload": workload,
        "late": late,
        "median": median_duration(durations),
        "priority_bp": (priority_sum * 1000) // total if total > 0 else 0,
        "completion_bp": basis_points(done, total),
        "utilization_bp": basis_points(done_duration, all_duration),
    }
    return stats

def stats_lines(tasks):
    stats = compute_stats(tasks)
    return [
        "TOTAL %d" % stats["total"],
        "PENDING %d" % stats["pending"],
        "SCHEDULED %d" % stats["scheduled"],
        "DONE %d" % stats["done"],
        "DURATION %d" % stats["duration"],
        "WORKLOAD %d" % stats["workload"],
        "LATE %d" % stats["late"],
        "MEDIAN_DURATION %d" % stats["median"],
        "PRIORITY_BP %d" % stats["priority_bp"],
        "COMPLETION_BP %d" % stats["completion_bp"],
        "UTILIZATION_BP %d" % stats["utilization_bp"],
    ]
