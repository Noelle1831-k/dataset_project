"""Task state container, lookup and capacity rules."""

CAPACITY = 500
HISTORY_LIMIT = 50


def new_task(task_id, name, priority, duration, deadline):
    return {
        "id": task_id,
        "name": name,
        "priority": priority,
        "duration": duration,
        "deadline": deadline,
        "status": 0,
        "start": -1,
        "end": -1,
    }


def create_state():
    return {
        "tasks": [],
        "history": [],
        "last_start": 0,
        "last_end": 0,
        "last_used": 0,
        "has_plan": False,
    }


def find_index(state, task_id):
    tasks = state["tasks"]
    index = 0
    while index < len(tasks):
        if tasks[index]["id"] == task_id:
            return index
        index += 1
    return -1


def find_task(state, task_id):
    index = find_index(state, task_id)
    if index < 0:
        return None
    return state["tasks"][index]


def insert_task(state, task):
    if len(state["tasks"]) >= CAPACITY:
        return False
    state["tasks"].append(task)
    return True


def remove_task(state, task_id):
    index = find_index(state, task_id)
    if index < 0:
        return None
    task = state["tasks"].pop(index)
    return task


def clear_schedule(state):
    for task in state["tasks"]:
        task["start"] = -1
        task["end"] = -1


def clone_task(task):
    return {
        "id": task["id"],
        "name": task["name"],
        "priority": task["priority"],
        "duration": task["duration"],
        "deadline": task["deadline"],
        "status": task["status"],
        "start": task["start"],
        "end": task["end"],
    }


def clone_state(state):
    copy = {
        "tasks": [clone_task(task) for task in state["tasks"]],
        "history": [],
        "last_start": state["last_start"],
        "last_end": state["last_end"],
        "last_used": state["last_used"],
        "has_plan": state["has_plan"],
    }
    return copy


def restore_state(state, snapshot):
    state["tasks"] = snapshot["tasks"]
    state["last_start"] = snapshot["last_start"]
    state["last_end"] = snapshot["last_end"]
    state["last_used"] = snapshot["last_used"]
    state["has_plan"] = snapshot["has_plan"]
