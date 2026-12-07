"""Integer statistical rollups and canonical employee output formatting."""

from domain import utilization


def mean_value(values):
    """Compute a non-negative floor mean."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_value(values):
    """Compute a floor median for odd and even populations."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Return the nearest-rank 90th percentile without float rounding."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[index]


class MetricsCalculator:
    """Produces compact workload summaries and employee lines."""

    def summary_line(self, registry, loads):
        """Format aggregate counts and load distribution statistics."""
        employees, tasks, open_tasks = registry.counts()
        total = sum(loads)
        return (f"SUMMARY employees={employees} tasks={tasks} open={open_tasks} "
                f"total_load={total} mean_load={mean_value(loads)} "
                f"median_load={median_value(loads)} p90_load={percentile90(loads)}")

    def employee_line(self, employee, load):
        """Format one canonical employee record for FILTER output."""
        return (f"EMP emp={employee.emp_id} name={employee.name} skill={employee.skill} "
                f"capacity={employee.capacity} load={load} "
                f"util={utilization(load, employee.capacity)}")
