"""Spatial predicates, mode filtering, and exact integer distance helpers."""


def squared_distance(vehicle, xpos, ypos):
    dx = vehicle["x"] - xpos
    dy = vehicle["y"] - ypos
    return dx * dx + dy * dy


def manhattan_distance(x1, y1, x2, y2):
    dx = x1 - x2
    dy = y1 - y2
    if dx < 0:
        dx = -dx
    if dy < 0:
        dy = -dy
    return dx + dy


def integer_sqrt(value):
    """Exact floor square root using a bounded binary search."""
    if value <= 0:
        return 0
    low = 0
    high = value
    answer = 0
    while low <= high:
        middle = low + (high - low) // 2
        square = middle * middle
        if square <= value:
            answer = middle
            low = middle + 1
        else:
            high = middle - 1
    return answer


def matches_mode(vehicle, mode):
    if mode == "*":
        return True
    return vehicle["mode"] == mode


def filter_mode(store, mode):
    result = []
    for vehicle in store.sorted_items():
        if matches_mode(vehicle, mode):
            result.append(vehicle)
    return result


def count_lines(store):
    lines = set()
    for vehicle in store.all_items():
        lines.add(vehicle["line"])
    return len(lines)
