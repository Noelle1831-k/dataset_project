"""Point container with identifier indexing and a hard capacity limit."""

MAX_POINTS = 256


def new_store():
    """Create an empty store; ids keeps deterministic insertion order."""
    return {"items": {}, "ids": []}


def point_count(store):
    return len(store["ids"])


def get_point(store, pid):
    return store["items"].get(pid)


def has_point(store, pid):
    return pid in store["items"]


def insert_point(store, pid, metric, value):
    """Insert a fresh point unless the capacity limit is already reached."""
    if point_count(store) >= MAX_POINTS:
        return False
    if pid in store["items"]:
        return False
    record = {"id": pid, "metric": metric, "value": value}
    store["items"][pid] = record
    store["ids"].append(pid)
    return True


def remove_point(store, pid):
    """Detach and return the record, or None when the id is unknown."""
    record = store["items"].pop(pid, None)
    if record is None:
        return None
    store["ids"].remove(pid)
    return record


def overwrite_value(store, pid, value):
    """Replace the value field and report the previous value."""
    item = store["items"].get(pid)
    if item is None:
        return None
    old_value = item["value"]
    item["value"] = value
    return old_value


def collect_metric(store, metric):
    """Collect records of one metric, or every record for the '*' selector."""
    picked = []
    for pid in store["ids"]:
        item = store["items"][pid]
        if metric == "*" or item["metric"] == metric:
            picked.append(item)
    return picked
