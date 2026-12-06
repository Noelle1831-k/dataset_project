"""Task filtering, range selection, and eligibility predicates."""

from store import emp_load, find_emp


def filter_tasks(store, status):
    """Return tasks matching ALL or one lifecycle state, ordered by id."""
    selected = []
    for task in store["tasks"]:
        if status == "ALL" or task["status"] == status.lower():
            selected.append(task)
    return selected


def is_eligible(store, emp, task):
    """True when an employee has the skill and enough free capacity."""
    if emp["skill"] != task["skill"]:
        return False
    return emp_load(store, emp["id"]) + task["effort"] <= emp["capacity"]


def skill_candidates(store, task):
    """List employees that can currently take a task."""
    candidates = []
    for emp in store["emps"]:
        if is_eligible(store, emp, task):
            candidates.append(emp)
    return candidates


def cmd_list(store, args):
    """Format a LIST response."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    status = args[0]
    if status not in ("ALL", "ACTIVE", "PENDING", "DONE"):
        return ["ERR ARG"]
    rows = ["LIST " + status]
    selected = filter_tasks(store, status)
    for task in selected:
        rows.append(
            "TASK {} {} {} {} {} {} {}".format(
                task["id"],
                task["project"],
                task["skill"],
                task["effort"],
                task["priority"],
                task["status"],
                task["emp"],
            )
        )
    rows.append("END " + str(len(selected)))
    return rows
