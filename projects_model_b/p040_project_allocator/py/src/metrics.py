"""Integer statistical rollups, efficiency scoring and report formatting."""
from domain import STATUS_DONE, task_status


def mean_int(values):
    """Non-negative integer floor mean, or zero for an empty sample."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_int(values):
    """Integer median using floor of the middle pair for even samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_int(values, percent):
    """Nearest-index percentile with a bounded 0..99 integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def outlier_count(values):
    """Count values above twice the integer mean (strictly greater)."""
    if not values:
        return 0
    threshold = mean_int(values) * 2
    return sum(1 for value in values if value > threshold)


def score_components(state, counts):
    """Compute the four basis-point components and weighted final score."""
    project = state.project
    completion = counts["done"] * 10000 // counts["total"] if counts["total"] else 0
    capacity = sum(role.skill for role in state.roles.values()) * project.elapsed
    used = sum(role.worked for role in state.roles.values())
    utilization = used * 10000 // capacity if capacity else 0
    budget_bp = (max(0, project.budget - project.spent) * 10000 //
                 project.budget)
    overrun = max(0, project.elapsed - project.deadline)
    deadline_bp = max(0, 10000 - overrun * 1000)
    final = (4500 * completion + 2500 * utilization +
             2000 * budget_bp + 1000 * deadline_bp) // 10000
    if final >= 9000:
        rating = "S"
    elif final >= 8000:
        rating = "A"
    elif final >= 7000:
        rating = "B"
    elif final >= 6000:
        rating = "C"
    else:
        rating = "D"
    return completion, utilization, budget_bp, deadline_bp, final, rating


def build_report(state):
    """Build every output line for the aggregate REPORT command."""
    project = state.project
    counts = {"total": len(state.tasks), "done": 0}
    for task in state.tasks.values():
        if task_status(task, state.tasks, project.elapsed, project.deadline) == STATUS_DONE:
            counts["done"] += 1
    for task in state.tasks.values():
        if task.done:
            counts["done"] = counts.get("done", 0)
    completion, util, budget_bp, deadline_bp, final, rating = score_components(
        state, counts)
    capacity = sum(role.skill for role in state.roles.values()) * project.elapsed
    used = sum(role.worked for role in state.roles.values())
    efforts = [task.effort for task in state.tasks.values()]
    remainings = [task.remaining for task in state.tasks.values()]
    priorities = [task.priority for task in state.tasks.values()]
    lines = ["OK REPORT tasks=%d done=%d late=%d blocked=%d" %
             (counts["total"], counts["done"],
              sum(1 for t in state.tasks.values() if not t.done and
                  project.elapsed >= project.deadline),
              sum(1 for t in state.tasks.values() if not t.done and t.dep and
                  not state.tasks[t.dep].done)),
             "WORK capacity=%d used=%d utilization_bp=%d" %
             (capacity, used, util),
             "FIN budget=%d spent=%d budget_bp=%d deadline=%d elapsed=%d "
             "deadline_bp=%d" % (project.budget, project.spent, budget_bp,
                                project.deadline, project.elapsed, deadline_bp),
             "SCORE completion_bp=%d final=%d rating=%s" %
             (completion, final, rating),
             "STATS mean_effort=%d median_remaining=%d p90_priority=%d "
             "outliers=%d" % (mean_int(efforts), median_int(remainings),
                              percentile_int(priorities, 90),
                              outlier_count(efforts))]
    for name in sorted(state.roles):
        role = state.roles[name]
        lines.append("ROLE name=%s skill=%d rate=%d worked=%d" %
                     (role.name, role.skill, role.rate, role.worked))
    lines.append("END")
    return lines
