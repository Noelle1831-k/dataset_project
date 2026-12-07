def cmd_get(store, name):
    if not store.contains(name):
        return "ERR UNKNOWN"
    return "VALUE " + name + " " + str(store.get(name))


def find_value(store, name):
    if not store.contains(name):
        return None
    return store.get(name)


def list_pairs(store):
    pairs = []
    for name, value in store.values():
        pairs.append((name, value))
    return pairs


def select_range(store, low, high):
    selected = []
    for name, value in store.values():
        if low <= value <= high:
            selected.append((name, value))
    return selected


def name_count(store):
    return store.size()
