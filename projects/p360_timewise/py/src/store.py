"""Task container: insertion, lookup, removal and ordered id scans."""

MAX_TASKS = 400


def new_store():
    """Create an empty store holding its tasks in an id-indexed dict."""
    return {"tasks": {}, "count": 0}


def has_task(store, task_id):
    """Check whether an id is currently allocated."""
    return task_id in store["tasks"]


def get_task(store, task_id):
    """Return the stored task dict or None."""
    return store["tasks"].get(task_id)


def task_count(store):
    """Current number of live tasks."""
    return store["count"]


def insert_task(store, task):
    """Insert a task, returning False when the store is saturated."""
    if store["count"] >= MAX_TASKS:
        return False
    if task["id"] in store["tasks"]:
        return False
    store["tasks"][task["id"]] = task
    store["count"] += 1
    return True


def remove_task(store, task_id):
    """Delete a task by id, returning the removed dict or None."""
    task = store["tasks"].pop(task_id, None)
    if task is None:
        return None
    store["count"] -= 1
    return task


def sort_ids(store):
    """Ascending id list, the canonical deterministic iteration order."""
    ids = []
    for task_id in store["tasks"]:
        ids.append(task_id)
    ids.sort()
    return ids


def ordered_tasks(store, wanted=None):
    """Walk ids ascending, optionally emitting only wanted ids."""
    result = []
    for task_id in sort_ids(store):
        if wanted is not None and task_id not in wanted:
            continue
        result.append(store["tasks"][task_id])
    return result


def clone_task(task):
    """Make a shallow field copy so history snapshots stay immutable."""
    copy = {}
    copy["id"] = task["id"]
    copy["priority"] = task["priority"]
    copy["duration"] = task["duration"]
    copy["deadline"] = task["deadline"]
    copy["status"] = task["status"]
    copy["title"] = task["title"]
    return copy


def replace_task(store, task):
    """Overwrite an existing entry, preserving the count."""
    if task["id"] not in store["tasks"]:
        return False
    store["tasks"][task["id"]] = task
    return True
