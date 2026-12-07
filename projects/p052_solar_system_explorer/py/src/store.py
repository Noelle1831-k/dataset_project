"""Catalog of celestial bodies plus the in-memory ship container."""

MAX_SHIPS = 40
HULL_CAP = 100

BODIES = [
    {"code": "SOL", "kind": "star", "dist": 0, "sci": 0, "parent": "-", "hazard": 0},
    {"code": "MER", "kind": "planet", "dist": 58, "sci": 4, "parent": "-", "hazard": 2},
    {"code": "VEN", "kind": "planet", "dist": 108, "sci": 6, "parent": "-", "hazard": 3},
    {"code": "EAR", "kind": "planet", "dist": 150, "sci": 9, "parent": "-", "hazard": 0},
    {"code": "LUN", "kind": "moon", "dist": 150, "sci": 7, "parent": "EAR", "hazard": 1},
    {"code": "MAR", "kind": "planet", "dist": 228, "sci": 8, "parent": "-", "hazard": 1},
    {"code": "JUP", "kind": "planet", "dist": 778, "sci": 14, "parent": "-", "hazard": 2},
    {"code": "EUR", "kind": "moon", "dist": 778, "sci": 12, "parent": "JUP", "hazard": 3},
    {"code": "SAT", "kind": "planet", "dist": 1427, "sci": 13, "parent": "-", "hazard": 0},
    {"code": "TIT", "kind": "moon", "dist": 1427, "sci": 15, "parent": "SAT", "hazard": 2},
    {"code": "NEP", "kind": "planet", "dist": 4495, "sci": 11, "parent": "-", "hazard": 4},
]


def body_count():
    return len(BODIES)


def find_body(code):
    i = 0
    while i < len(BODIES):
        if BODIES[i]["code"] == code:
            return i
        i += 1
    return -1


def travel_cost(from_idx, to_idx):
    if from_idx == to_idx:
        return 0
    delta = BODIES[from_idx]["dist"] - BODIES[to_idx]["dist"]
    if delta < 0:
        delta = -delta
    return (delta * 3) // 100 + 1


def new_store():
    return {"ships": []}


def find_ship(store, ship_id):
    for ship in store["ships"]:
        if ship["id"] == ship_id:
            return ship
    return None


def make_ship(ship_id, fuel, hull):
    scanned = [0] * body_count()
    visited = [0] * body_count()
    visited[0] = 1
    return {
        "id": ship_id,
        "fuel": fuel,
        "hull": hull,
        "pos": 0,
        "science": 0,
        "scans": 0,
        "status": "ok",
        "visited": visited,
        "scanned": scanned,
    }


def add_ship(store, ship_id, fuel, hull):
    if len(store["ships"]) >= MAX_SHIPS:
        return None
    ship = make_ship(ship_id, fuel, hull)
    store["ships"].append(ship)
    return ship
