"""Productivity statistics and canonical REPORT output formatting."""
from domain import DONE, MAX_START, PLANNED, SKIPPED
from lexer import parse_uint

REPORT_KEYS = ("from", "to")


def basis_points(numerator, denominator):
    """Return floor(numerator * 10000 / denominator), or 0 when empty."""
    if denominator <= 0:
        return 0
    return numerator * 10000 // denominator


def percentile_index(total, percent):
    """Return the zero-based nearest-rank index for an integer percentile."""
    if total <= 0:
        return 0
    index = (percent * total + 99) // 100 - 1
    return max(0, min(total - 1, index))


def compute_metrics(tasks, low, high):
    """Compute integer-only counts, duration statistics, and load basis points."""
    selected = [task for task in tasks if low <= task.start <= high]
    count = len(selected)
    counts = {DONE: 0, PLANNED: 0, SKIPPED: 0}
    total_priority = 0
    durations = []
    planned_minutes = 0
    for task in selected:
        counts[task.status] += 1
        total_priority += task.priority
        durations.append(task.duration)
        if task.status == PLANNED:
            planned_minutes += task.duration
    durations.sort()
    median = durations[(count - 1) // 2] if count else 0
    p90 = durations[percentile_index(count, 90)] if count else 0
    completion = basis_points(counts[DONE], counts[DONE] + counts[SKIPPED])
    window = high - low + 1
    load = basis_points(planned_minutes, window)
    return {
        "count": count,
        "planned": counts[PLANNED],
        "done": counts[DONE],
        "skipped": counts[SKIPPED],
        "minutes": planned_minutes,
        "avg_priority_bps": basis_points(total_priority, count),
        "median_duration": median,
        "p90_duration": p90,
        "completion_bps": completion,
        "load_bps": min(10000, load),
    }


def _window(pairs, key, default):
    if key not in pairs:
        return default, None
    value = parse_uint(pairs[key])
    if value is None:
        return None, "FORMAT"
    if value < 0 or value > MAX_START:
        return None, "RANGE"
    return value, None


def run_report(tasks, pairs):
    """Validate REPORT window arguments and render one aggregate record."""
    for key in pairs:
        if key not in REPORT_KEYS:
            return ["ERR ARG"]
    low, error = _window(pairs, "from", 0)
    if error is not None:
        return ["ERR " + error]
    high, error = _window(pairs, "to", MAX_START)
    if error is not None:
        return ["ERR " + error]
    if low > high:
        return ["ERR RANGE"]
    values = compute_metrics(tasks, low, high)
    return ["REPORT count={count} planned={planned} done={done} "
            "skipped={skipped} minutes={minutes} "
            "avg_priority_bps={avg_priority_bps} "
            "median_duration={median_duration} "
            "p90_duration={p90_duration} "
            "completion_bps={completion_bps} load_bps={load_bps}".format(
                **values)]
