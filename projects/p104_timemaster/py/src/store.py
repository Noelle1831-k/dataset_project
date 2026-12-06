"""Task container, id index and capacity guards."""

MAX_TASKS = 64
MAX_HISTORY = 256


def new_store():
    return {"tasks": {}, "history": [], "seq": 0}


def task_count(store):
    return len(store["tasks"])


def has_task(store, task_id):
    return task_id in store["tasks"]


def get_task(store, task_id):
    return store["tasks"].get(task_id)


def make_task(task_id, name, priority, duration, slot):
    return {
        "id": task_id,
        "name": name,
        "priority": priority,
        "duration": duration,
        "slot": slot,
    }


def insert_task(store, task):
    if len(store["tasks"]) >= MAX_TASKS:
        return False
    store["tasks"][task["id"]] = task
    store["seq"] += 1
    return True


def delete_task(store, task_id):
    if task_id not in store["tasks"]:
        return None
    removed = store["tasks"].pop(task_id)
    store["seq"] += 1
    return removed


def task_ids(store):
    return sorted(store["tasks"].keys())


def all_tasks(store):
    return [store["tasks"][key] for key in task_ids(store)]


def can_restore(store):
    return len(store["tasks"]) < MAX_TASKS
