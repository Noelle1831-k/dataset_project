"""Core entity containers, indexing, and workload helpers."""

MAX_HISTORY = 8192


def make_store():
    """Create an empty engine state."""
    return {"emps": [], "tasks": [], "history": []}


def find_emp(store, emp_id):
    """Return the employee index or -1 when it is absent."""
    emps = store["emps"]
    i = 0
    while i < len(emps):
        if emps[i]["id"] == emp_id:
            return i
        i += 1
    return -1


def find_task(store, task_id):
    """Return the task index or -1 when it is absent."""
    tasks = store["tasks"]
    for i in range(len(tasks)):
        if tasks[i]["id"] == task_id:
            return i
    return -1


def emp_load(store, emp_id):
    """Total effort among active tasks assigned to an employee."""
    total = 0
    for task in store["tasks"]:
        if task["status"] == "active" and task["emp"] == emp_id:
            total += task["effort"]
    return total


def active_task_count(store, emp_id):
    """Count active tasks for a given employee."""
    count = 0
    for task in store["tasks"]:
        if task["status"] == "active" and task["emp"] == emp_id:
            count += 1
    return count


def insert_emp(store, emp):
    """Insert an employee while preserving ascending id order."""
    emps = store["emps"]
    pos = 0
    while pos < len(emps) and emps[pos]["id"] < emp["id"]:
        pos += 1
    emps.insert(pos, emp)


def insert_task(store, task):
    """Insert a task while preserving ascending id order."""
    tasks = store["tasks"]
    pos = 0
    while pos < len(tasks) and tasks[pos]["id"] < task["id"]:
        pos += 1
    tasks.insert(pos, task)


def remove_emp(store, emp_id):
    """Remove an employee if present and return the removed record."""
    index = find_emp(store, emp_id)
    if index < 0:
        return None
    emp = store["emps"].pop(index)
    return emp


def remove_task(store, task_id):
    """Remove a task if present and return the removed record."""
    index = find_task(store, task_id)
    if index < 0:
        return None
    task = store["tasks"].pop(index)
    return task


def push_history(store, record):
    """Remember one inverse operation, dropping oldest when full."""
    history = store["history"]
    if len(history) >= MAX_HISTORY:
        history.pop(0)
    history.append(record)


def clone_task(task):
    """Copy a task so history snapshots are independent."""
    return {
        "id": task["id"],
        "project": task["project"],
        "skill": task["skill"],
        "effort": task["effort"],
        "priority": task["priority"],
        "status": task["status"],
        "emp": task["emp"],
    }
