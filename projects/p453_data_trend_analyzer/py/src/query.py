"""Direction predicates, ordering keys and filtered collection for rankings."""

DIRECTIONS = ("UP", "DOWN", "FLAT", "ALL")


def classify(score):
    if score >= 100:
        return "UP"
    if score <= -100:
        return "DOWN"
    return "FLAT"


def normalize(direction):
    if direction in DIRECTIONS:
        return direction
    return None


def accepts(score, direction):
    if direction not in DIRECTIONS:
        return False
    return direction == "ALL" or classify(score) == direction


def collect(entries, direction):
    result = []
    for entry in entries:
        if accepts(entry["trend"]["score"], direction):
            result.append(entry)
    return result


def order_key(entry, direction):
    trend = entry["trend"]
    ident = entry["series"].id
    if direction == "DOWN":
        return trend["score"], trend["vol"], ident
    return -trend["score"], trend["vol"], ident
