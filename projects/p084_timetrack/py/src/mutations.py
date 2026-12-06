"""Create, update and delete state transitions with undo recording."""

from history import record


def add_entry(store, history, entry_id, category, minutes):
    if store.contains(entry_id):
        return "ERR DUP"
    if not store.put(entry_id, category, minutes):
        return "ERR FULL"
    record(history, entry_id, None, 0, False)
    return "OK ADD " + entry_id


def update_entry(store, history, entry_id, category, minutes):
    current = store.find(entry_id)
    if current is None:
        return "ERR NOID"
    previous_category = current.category
    previous_minutes = current.minutes
    if not store.put(entry_id, category, minutes):
        return "ERR FULL"
    record(history, entry_id, previous_category, previous_minutes, True)
    return "OK UPDATE " + entry_id


def delete_entry(store, history, entry_id):
    current = store.find(entry_id)
    if current is None:
        return "ERR NOID"
    record(history, entry_id, current.category, current.minutes, True)
    store.remove(entry_id)
    return "OK DEL " + entry_id
