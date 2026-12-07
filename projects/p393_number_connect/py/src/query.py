def range_stats(store, r1, c1, r2, c2):
    if not store.in_bounds(r1, c1) or not store.in_bounds(r2, c2):
        return None
    top = min(r1, r2)
    bottom = max(r1, r2)
    left = min(c1, c2)
    right = max(c1, c2)
    count = 0
    total = 0
    smallest = 0
    largest = 0
    for r in range(top, bottom + 1):
        for c in range(left, right + 1):
            value = store.get(r, c)
            if value == 0:
                continue
            count += 1
            total += value
            if smallest == 0 or value < smallest:
                smallest = value
            if value > largest:
                largest = value
    return (count, total, smallest, largest)


def next_value(store):
    if len(store.path) == 0:
        return 1
    last = store.path[-1]
    value = store.get(last[0], last[1]) + 1
    if value > store.target:
        return 0
    return value


def candidate_cells(store):
    expected = next_value(store)
    result = []
    if expected == 0:
        return result
    for r in range(1, store.rows + 1):
        for c in range(1, store.cols + 1):
            if store.get(r, c) != expected:
                continue
            if store.path_contains(r, c):
                continue
            result.append((r, c, expected))
    return result


def mobility(store, r, c, following):
    if following <= 0 or following > store.target:
        return 0
    count = 0
    directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
    for dr, dc in directions:
        nr = r + dr
        nc = c + dc
        if not store.in_bounds(nr, nc):
            continue
        if store.path_contains(nr, nc):
            continue
        if store.get(nr, nc) == following:
            count += 1
    return count


def count_occupied(store):
    count = 0
    for r in range(1, store.rows + 1):
        for c in range(1, store.cols + 1):
            if store.get(r, c) > 0:
                count += 1
    return count
