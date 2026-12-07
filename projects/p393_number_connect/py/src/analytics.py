def is_complete(store):
    if not store.initialized:
        return False
    return len(store.path) == store.target


def path_score(store):
    length = len(store.path)
    total = 100 * length + store.path_sum()
    if is_complete(store):
        total += 1000
    return total


def placed_count(store):
    count = 0
    for r in range(1, store.rows + 1):
        for c in range(1, store.cols + 1):
            if store.get(r, c) > 0:
                count += 1
    return count


def occupied_average(store):
    count = 0
    total = 0
    for r in range(1, store.rows + 1):
        for c in range(1, store.cols + 1):
            value = store.get(r, c)
            if value > 0:
                count += 1
                total += value
    if count == 0:
        return 0
    return total // count


def stats_line(store, hist):
    placed = placed_count(store)
    complete = 1 if is_complete(store) else 0
    average = occupied_average(store)
    return (
        store.rows,
        store.cols,
        store.target,
        placed,
        len(store.path),
        hist.steps,
        hist.undos,
        path_score(store),
        complete,
        average,
    )
