"""Entity containers, status derivation and id-ordered storage primitives."""

MAX_TASKS = 2000
STATUS_OPEN = "OPEN"
STATUS_ACTIVE = "ACTIVE"
STATUS_DONE = "DONE"


def make_task(task_id, title, assignee, priority, deadline, effort):
    return {
        "id": task_id,
        "title": title,
        "assignee": assignee,
        "priority": priority,
        "deadline": deadline,
        "effort": effort,
        "progress": 0,
    }


def new_store():
    return {"tasks": [], "history": [], "dropped": 0}


def status_of(task):
    if task["progress"] >= 100:
        return STATUS_DONE
    if task["progress"] <= 0:
        return STATUS_OPEN
    return STATUS_ACTIVE


def find_index(store, task_id):
    tasks = store["tasks"]
    index = 0
    while index < len(tasks):
        if tasks[index]["id"] == task_id:
            return index
        if tasks[index]["id"] > task_id:
            return -1
        index += 1
    return -1


def find_task(store, task_id):
    index = find_index(store, task_id)
    if index < 0:
        return None
    return store["tasks"][index]


def insert_task(store, task):
    tasks = store["tasks"]
    index = len(tasks)
    while index > 0 and tasks[index - 1]["id"] > task["id"]:
        index -= 1
    tasks.insert(index, task)
    return index


def remove_at(store, index):
    return store["tasks"].pop(index)


def count_tasks(store):
    return len(store["tasks"])


def snapshot(task):
    return dict(task)


def restore(store, task):
    return insert_task(store, dict(task))
