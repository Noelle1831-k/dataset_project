"""Integer statistical rollups and REPORT line formatting."""


def mean_x100(values):
    """Floor of the arithmetic mean scaled by one hundred."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total * 100 // len(values)


def median_x100(values):
    """Floor of the median scaled by one hundred."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle] * 100
    return (ordered[middle - 1] + ordered[middle]) * 50


def percentile_x100(values, percent):
    """Nearest-rank percentile scaled by one hundred."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index] * 100


def outliers(loads):
    """Employees whose load exceeds one and a half times the mean load."""
    mean_load = mean_x100(loads)
    count = 0
    for load in loads:
        if load * 100 > mean_load * 3 // 2:
            count += 1
    return count


def report(repo):
    """Build the six-line aggregate report for the current workspace."""
    counts = repo.counts()
    effort = repo.assigned_effort()
    capacity = repo.total_capacity()
    utilization = effort * 10000 // capacity if capacity else 0
    skills = [employee.skill for employee in repo.employees.values()]
    loads = [employee.load for employee in repo.employees.values()]
    efforts = [task.effort for task in repo.tasks.values()]
    lines = [
        "REPORT employees=%d tasks=%d open=%d active=%d complete=%d"
        % (
            counts["employees"],
            counts["tasks"],
            counts["open"],
            counts["active"],
            counts["complete"],
        ),
        "UTIL bps=%d" % utilization,
        "SKILL_MEAN x100=%d" % mean_x100(skills),
        "LOAD_MEDIAN x100=%d" % median_x100(loads),
        "EFFORT_P90 x100=%d" % percentile_x100(efforts, 90),
        "OUTLIERS count=%d" % outliers(loads),
    ]
    return lines
