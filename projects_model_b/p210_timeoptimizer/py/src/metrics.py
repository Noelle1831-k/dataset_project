"""Integer-only statistical rollups and canonical protocol formatters."""


def duration_stats(tasks):
    """Compute total, floor mean, lower median, and nearest-rank p90."""
    n = len(tasks)
    if n == 0:
        return 0, 0, 0, 0
    values = sorted(task.dur for task in tasks)
    total = sum(values)
    avg = total // n
    if n % 2:
        median = values[n // 2]
    else:
        median = (values[n // 2 - 1] + values[n // 2]) // 2
    rank = (9 * n + 9) // 10
    p90 = values[rank - 1]
    return total, avg, median, p90


def format_plan(plan):
    """Render the canonical one-line SCHEDULE result."""
    order = ",".join(plan["order"]) if plan["order"] else "-"
    return ("PLAN count={} makespan={} late={} total_late={} order={}"
            .format(plan["count"], plan["makespan"], plan["late"],
                    plan["total_late"], order))


def format_filter(ids):
    """Render the canonical one-line FILTER result."""
    body = ",".join(ids) if ids else "-"
    return "FILTER count={} ids={}".format(len(ids), body)


def report_line(tasks, plan, version):
    """Assemble the full integer statistics report."""
    total, avg, median, p90 = duration_stats(tasks)
    done = sum(1 for task in tasks if task.done)
    pending = len(tasks) - done
    return ("REPORT tasks={} done={} pending={} total={} avg={} median={} "
            "p90={} late={} total_late={} version={}").format(
                len(tasks), done, pending, total, avg, median, p90,
                plan["late"], plan["total_late"], version)
