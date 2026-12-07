def chebyshev(x1, y1, x2, y2):
    dx = x1 - x2
    dy = y1 - y2
    if dx < 0:
        dx = -dx
    if dy < 0:
        dy = -dy
    return dx if dx > dy else dy


def top_enemies(state, limit):
    """Threat-first deterministic ranking with hp and id tie-breaks."""
    candidates = []
    for entity in state["entities"]:
        if entity["kind"] == "E":
            candidates.append(entity)
    candidates.sort(key=lambda item: (-item["threat"], -item["hp"], item["id"]))
    if len(candidates) > limit:
        return candidates[:limit]
    return candidates


def nearest_enemy(state):
    best = 999
    found = False
    for entity in state["entities"]:
        if entity["kind"] != "E":
            continue
        distance = chebyshev(entity["x"], entity["y"], state["ship"]["x"], state["ship"]["y"])
        if not found or distance < best:
            best = distance
            found = True
    return best


def threat_summary(state):
    threats = []
    for entity in state["entities"]:
        if entity["kind"] == "E":
            threats.append(entity["threat"])
    threats.sort()
    if not threats:
        return 0, 0, 0, 0, 0
    total = sum(threats)
    count = len(threats)
    average = total // count
    middle = count // 2
    if count % 2 == 1:
        median = threats[middle]
    else:
        median = (threats[middle - 1] + threats[middle]) // 2
    high = 0
    for value in threats:
        if value > average:
            high += 1
    return total, average, median, high, threats[-1]
