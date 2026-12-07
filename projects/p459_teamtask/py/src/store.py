def new_store():
    return {
        "tasks": {},
        "members": {},
        "history": [],
        "now": 0,
        "seq": 0,
    }


def copy_task(task):
    if task is None:
        return None
    return {
        "id": task["id"],
        "title": task["title"],
        "assignee": task["assignee"],
        "priority": task["priority"],
        "deadline": task["deadline"],
        "estimate": task["estimate"],
        "logged": task["logged"],
        "status": task["status"],
    }


def copy_member(member):
    if member is None:
        return None
    return {"id": member["id"], "name": member["name"], "capacity": member["capacity"]}


def find_task(store, tid):
    return store["tasks"].get(tid)


def find_member(store, mid):
    return store["members"].get(mid)


def progress_of(task):
    estimate = task["estimate"]
    if estimate <= 0:
        return 0
    value = task["logged"] * 100 // estimate
    if value > 100:
        return 100
    return value


def sorted_task_ids(store):
    return sorted(store["tasks"].keys())


def bump_seq(store):
    store["seq"] = store["seq"] + 1
    return store["seq"]


def task_total(store, key):
    total = 0
    for task in store["tasks"].values():
        total += task[key]
    return total
