"""Predicate filtering and deterministic multi-key task ordering."""
from domain import task_status


def task_matches(state, task, status, role_name, tid, min_priority,
                 effort_min, effort_max):
    """Apply all inclusive filters to one task."""
    if status != "all":
        current = task_status(task, state.tasks, state.project.elapsed,
                              state.project.deadline)
        if current != status:
            return False
    if role_name and task.role != role_name:
        return False
    if tid and task.tid != tid:
        return False
    if task.priority < min_priority:
        return False
    return effort_min <= task.effort <= effort_max


def sort_tasks(tasks, sort_key):
    """Return a newly ordered list without mutating registry order."""
    ordered = list(tasks)
    if sort_key == "id":
        ordered.sort(key=lambda task: task.tid)
    elif sort_key == "remaining":
        ordered.sort(key=lambda task: (-task.remaining, task.tid))
    elif sort_key == "status":
        ordered.sort(key=lambda task: (task.status, -task.priority, task.tid))
    else:
        ordered.sort(key=lambda task: (-task.priority, task.tid))
    return ordered


def filter_tasks(state, status, role_name, tid, min_priority,
                 effort_min, effort_max, sort_key):
    """Scan the registry and return matching tasks in requested order."""
    matches = []
    for task in state.tasks.values():
        task.status = task_status(task, state.tasks, state.project.elapsed,
                                  state.project.deadline)
        if task_matches(state, task, status, role_name, tid, min_priority,
                        effort_min, effort_max):
            matches.append(task)
    return sort_tasks(matches, sort_key)


def render_task(state, task):
    """Render the canonical one-line task view."""
    dep = task.dep if task.dep else "-"
    done_at = str(task.done_at) if task.done_at >= 0 else "-"
    status = task_status(task, state.tasks, state.project.elapsed,
                         state.project.deadline)
    return ("TASK id=%s role=%s status=%s rem=%d effort=%d priority=%d "
            "dep=%s done_at=%s" %
            (task.tid, task.role, status, task.remaining, task.effort,
             task.priority, dep, done_at))
