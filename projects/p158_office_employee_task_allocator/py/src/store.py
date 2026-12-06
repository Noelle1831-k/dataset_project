"""Entity containers, lookup, ordering and workload accounting."""

MAX_EMPS = 128
MAX_TASKS = 512


class Store:
    def __init__(self):
        self.emps = {}
        self.tasks = {}

    def emp_count(self):
        return len(self.emps)

    def task_count(self):
        return len(self.tasks)


def new_store():
    return Store()


def find_emp(store, eid):
    if eid in store.emps:
        return store.emps[eid]
    return None


def find_task(store, tid):
    if tid in store.tasks:
        return store.tasks[tid]
    return None


def insert_emp(store, emp):
    store.emps[emp["id"]] = emp


def insert_task(store, task):
    store.tasks[task["id"]] = task


def delete_emp(store, eid):
    if eid in store.emps:
        del store.emps[eid]
        return True
    return False


def delete_task(store, tid):
    if tid in store.tasks:
        del store.tasks[tid]
        return True
    return False


def task_state(task):
    if task["pct"] >= 100:
        return "DONE"
    return "OPEN"


def is_active(task):
    return task["pct"] < 100


def emp_load(store, eid):
    """Sum of hours of assigned and not yet completed tasks."""
    total = 0
    for task in store.tasks.values():
        if task["emp"] == eid and task["pct"] < 100:
            total += task["hours"]
    return total


def emp_active_count(store, eid):
    count = 0
    for task in store.tasks.values():
        if task["emp"] == eid and task["pct"] < 100:
            count += 1
    return count


def emp_tasks(store, eid):
    picked = []
    for task in store.tasks.values():
        if task["emp"] == eid:
            picked.append(task)
    return picked


def emp_has_skill(emp, skill):
    for item in emp["skills"]:
        if item == skill:
            return True
    return False


def util_bp(load, capacity):
    """Utilization in basis points, exact floor on non-negative values."""
    if capacity <= 0:
        return 0
    if load <= 0:
        return 0
    return (load * 10000) // capacity


def sorted_emps(store):
    return sorted(store.emps.values(), key=lambda emp: emp["id"])


def sorted_tasks(store):
    return sorted(store.tasks.values(), key=lambda task: task["id"])
