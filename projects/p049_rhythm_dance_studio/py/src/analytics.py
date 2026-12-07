"""Aggregate business metrics with integer-only arithmetic."""
from store import booked_count


def _median(values):
    """Floor median of a sorted integer list."""
    if not values:
        return 0
    values = sorted(values)
    size = len(values)
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def stats_lines(state):
    """Build the three-line STATS report."""
    instructors = len(state["instructors"])
    classes = len(state["classes"])
    gross = 0
    sessions = 0
    students = 0
    quality_sum = 0
    booked = 0
    capacity = 0
    revenues = []
    for record in state["classes"]:
        gross += record["revenue"]
        sessions += record["sessions"]
        students += record["students"]
        quality_sum += record["quality_sum"]
        booked += booked_count(record)
        capacity += record["capacity"]
        revenues.append(record["revenue"])
    average = quality_sum // sessions if sessions > 0 else 0
    utilization = booked * 10000 // capacity if capacity > 0 else 0
    profit = gross - state["payroll"]
    lines = ["STATS cash=" + str(state["cash"]) + " instructors=" + str(instructors) +
             " classes=" + str(classes) + " booked=" + str(booked)]
    lines.append("TOTALS sessions=" + str(sessions) + " students=" + str(students) +
                 " gross=" + str(gross) + " payroll=" + str(state["payroll"]) +
                 " profit=" + str(profit))
    lines.append("METRICS avg_quality=" + str(average) + " median_revenue=" +
                 str(_median(revenues)) + " utilization=" + str(utilization))
    return lines
