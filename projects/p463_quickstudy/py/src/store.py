"""In-memory summary containers and lookup helpers."""

MAX_ITEMS = 200
items = []


def reset():
    items.clear()


def size():
    return len(items)


def find_index(item_id):
    for index in range(len(items)):
        if items[index]["id"] == item_id:
            return index
    return -1


def get(item_id):
    index = find_index(item_id)
    if index < 0:
        return None
    return items[index]


def insert(record):
    if len(items) >= MAX_ITEMS:
        return False
    items.append(record)
    return True


def remove_at(index):
    if index < 0 or index >= len(items):
        return None
    record = items.pop(index)
    return record


def replace_all(records):
    items.clear()
    for record in records:
        items.append(record)


def clone_items():
    copied = []
    for record in items:
        copied.append(dict(record))
    return copied


def sorted_items():
    ordered = list(items)
    ordered.sort(key=lambda record: record["id"])
    return ordered
