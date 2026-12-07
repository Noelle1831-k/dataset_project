"""Core in-memory filter store and lookup helpers."""

MAX_FILTERS = 200


def new_store():
    return []


def make_filter(fid, name, category, tags, strength, favorite):
    """Construct the canonical record shape shared by all operations."""
    return {
        "id": fid,
        "name": name,
        "category": category,
        "tags": list(tags),
        "strength": strength,
        "favorite": favorite,
    }


def find_index(store, fid):
    for idx in range(len(store)):
        if store[idx]["id"] == fid:
            return idx
    return -1


def find_filter(store, fid):
    idx = find_index(store, fid)
    if idx < 0:
        return None
    return store[idx]


def add_filter(store, record):
    if len(store) >= MAX_FILTERS:
        return False
    store.append(record)
    return True


def remove_filter(store, fid):
    idx = find_index(store, fid)
    if idx < 0:
        return None
    return store.pop(idx)


def clone_filters(store):
    """Deep-copy only the primitive/list fields used by snapshots."""
    copy = []
    for item in store:
        copy.append({
            "id": item["id"],
            "name": item["name"],
            "category": item["category"],
            "tags": list(item["tags"]),
            "strength": item["strength"],
            "favorite": item["favorite"],
        })
    return copy


def store_count(store):
    return len(store)
