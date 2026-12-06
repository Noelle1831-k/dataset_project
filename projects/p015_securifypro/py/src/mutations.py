def add_record(store, history, record):
    if store.exists(record["id"]):
        return "DUP"
    store.add(record)
    history.record("ADD", record["id"], None, dict(record))
    return None


def update_record(store, history, record):
    before = store.get(record["id"])
    if before is None:
        return "NOENT"
    old_copy = dict(before)
    store.update(record)
    history.record("UPDATE", record["id"], old_copy, dict(record))
    return None


def delete_record(store, history, record_id):
    before = store.get(record_id)
    if before is None:
        return "NOENT"
    old_copy = dict(before)
    store.remove(record_id)
    history.record("DELETE", record_id, old_copy, None)
    return None


def undo_last(store, history):
    snapshot = history.pop()
    if snapshot is None:
        return "EMPTY"
    kind = snapshot["kind"]
    record_id = snapshot["id"]
    if kind == "ADD":
        store.remove(record_id)
    elif kind == "UPDATE":
        store.update(snapshot["before"])
    elif kind == "DELETE":
        store.add(snapshot["before"])
    return kind


def churn(store, history, additions, deletions):
    changed = 0
    for record in additions:
        if add_record(store, history, record) is None:
            changed += 1
    for record_id in deletions:
        if delete_record(store, history, record_id) is None:
            changed += 1
    return changed
