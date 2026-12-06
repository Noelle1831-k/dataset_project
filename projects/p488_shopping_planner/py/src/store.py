"""In-memory shopping lists and item records with index lookups."""

MAX_LISTS = 256
MAX_ITEMS = 2048

lists = []
items = []


def reset():
    """Clear both registries so a process can start from a blank plan."""
    del lists[:]
    del items[:]


def make_list(list_id, name, capacity):
    return {"id": list_id, "name": name, "capacity": capacity}


def make_item(item_id, list_id, name, category, qty, price, zone, priority, done):
    return {
        "id": item_id,
        "list_id": list_id,
        "name": name,
        "category": category,
        "qty": qty,
        "price": price,
        "zone": zone,
        "priority": priority,
        "done": done,
    }


def find_list(list_id):
    for entry in lists:
        if entry["id"] == list_id:
            return entry
    return None


def find_item(item_id):
    for entry in items:
        if entry["id"] == item_id:
            return entry
    return None


def list_index(list_id):
    for pos in range(len(lists)):
        if lists[pos]["id"] == list_id:
            return pos
    return -1


def item_index(item_id):
    for pos in range(len(items)):
        if items[pos]["id"] == item_id:
            return pos
    return -1


def add_list(list_id, name, capacity):
    if len(lists) >= MAX_LISTS or find_list(list_id) is not None:
        return False
    lists.append(make_list(list_id, name, capacity))
    return True


def add_item(record):
    if len(items) >= MAX_ITEMS or find_item(record["id"]) is not None:
        return False
    items.append(record)
    return True


def remove_item(item_id):
    pos = item_index(item_id)
    if pos < 0:
        return None
    removed = items[pos]
    del items[pos]
    return removed


def remove_list(list_id):
    pos = list_index(list_id)
    if pos < 0:
        return False
    del lists[pos]
    keep = []
    for entry in items:
        if entry["list_id"] != list_id:
            keep.append(entry)
    del items[:]
    items.extend(keep)
    return True


def count_in_list(list_id):
    total = 0
    for entry in items:
        if entry["list_id"] == list_id:
            total += 1
    return total


def items_of_list(list_id):
    picked = []
    for entry in items:
        if entry["list_id"] == list_id:
            picked.append(entry)
    return picked
