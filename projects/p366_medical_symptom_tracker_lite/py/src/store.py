"""Core symptom record storage: capacity, id lookup and ordered removal."""

MAX_ENTRIES = 512
MAX_HISTORY = 1024


def create_store():
    """Build an empty ledger with an append-ordered record list."""
    return {"records": [], "capacity": MAX_ENTRIES}


def record(id, day, symptom, severity, duration):
    """Construct one immutable-in-shape record dictionary."""
    return {
        "id": id,
        "day": day,
        "symptom": symptom,
        "severity": severity,
        "duration": duration,
    }


def find_index(store, id):
    """Return the array position of a record id, or -1 when absent."""
    records = store["records"]
    index = 0
    while index < len(records):
        if records[index]["id"] == id:
            return index
        index += 1
    return -1


def by_id(store, id):
    """Look up a live record by its primary key."""
    index = find_index(store, id)
    if index < 0:
        return None
    return store["records"][index]


def is_full(store):
    return len(store["records"]) >= store["capacity"]


def append_record(store, item):
    """Append only when capacity allows; returns True on success."""
    if is_full(store):
        return False
    store["records"].append(item)
    return True


def remove_at(store, index):
    """Remove a position while keeping the remaining scan order stable."""
    records = store["records"]
    del records[index]
    return records


def count(store):
    return len(store["records"])
