"""Integer statistical rollups and canonical output formatters."""


def format_task(task):
    """Render one TASK record with explicit unscheduled sentinels."""
    return (
        f"TASK id={task.id} name={task.name} prio={task.prio} dur={task.dur} "
        f"deadline={task.deadline} status={task.status} start={task.start} "
        f"end={task.end}"
    )


def calculate_report(tasks, window_begin, window_end):
    """Compute count, means, median, p90, planned minutes and utilization."""
    count = len(tasks)
    scheduled = sum(1 for task in tasks if task.scheduled)
    unscheduled = count - scheduled
    prio_values = sorted(task.prio for task in tasks)
    prio_sum = sum(prio_values)
    dur_sum = sum(task.dur for task in tasks)
    planned = sum(task.dur for task in tasks if task.scheduled)
    span = window_end - window_begin
    mean_bp = (prio_sum * 10000) // count if count else 0
    dur_mean = dur_sum // count if count else 0
    median = 0
    p90 = 0
    if count:
        middle = count // 2
        if count % 2:
            median = prio_values[middle]
        else:
            median = (prio_values[middle - 1] + prio_values[middle]) // 2
        rank = (9 * count + 9) // 10
        p90 = prio_values[max(0, rank - 1)]
    util_bp = (planned * 10000) // span if span else 0
    return (
        f"REPORT count={count} scheduled={scheduled} unscheduled={unscheduled} "
        f"prio_mean_bp={mean_bp} dur_mean={dur_mean} median_prio={median} "
        f"p90_prio={p90} planned={planned} util_bp={util_bp}"
    )


def render_report(tasks, window_begin, window_end):
    return [calculate_report(tasks, window_begin, window_end)]


def render_tasks(tasks):
    """Return NONE for an empty selection or one canonical line per task."""
    if not tasks:
        return ["NONE"]
    return [format_task(task) for task in tasks]
