"""Static world data, expedition state and snapshot helpers."""

SITES = [
    {"id": "S1", "depth": 20, "hazard": 1},
    {"id": "S2", "depth": 45, "hazard": 2},
    {"id": "S3", "depth": 70, "hazard": 3},
    {"id": "S4", "depth": 90, "hazard": 4},
    {"id": "S5", "depth": 30, "hazard": 0},
]

TREASURES = [
    {"id": "T01", "site": "S1", "value": 120, "weight": 4},
    {"id": "T02", "site": "S1", "value": 80, "weight": 2},
    {"id": "T03", "site": "S2", "value": 300, "weight": 7},
    {"id": "T04", "site": "S2", "value": 150, "weight": 3},
    {"id": "T05", "site": "S3", "value": 500, "weight": 10},
    {"id": "T06", "site": "S3", "value": 210, "weight": 5},
    {"id": "T07", "site": "S4", "value": 800, "weight": 15},
    {"id": "T08", "site": "S4", "value": 400, "weight": 8},
    {"id": "T09", "site": "S5", "value": 60, "weight": 1},
    {"id": "T10", "site": "S5", "value": 300, "weight": 6},
    {"id": "T11", "site": "S4", "value": 300, "weight": 7},
]


def create_state(oxygen, capacity):
    return {
        "initialized": True,
        "oxygen": oxygen,
        "capacity": capacity,
        "current": None,
        "score": 0,
        "ops": 0,
        "undos": 0,
        "dives": 0,
        "scans": 0,
        "visits": [0] * len(SITES),
        "revealed": [False] * len(TREASURES),
        "collected": [False] * len(TREASURES),
        "history": [],
    }


def find_site(site_id):
    for index in range(len(SITES)):
        if SITES[index]["id"] == site_id:
            return index
    return None


def find_treasure(treasure_id):
    for index in range(len(TREASURES)):
        if TREASURES[index]["id"] == treasure_id:
            return index
    return None


def used_weight(state):
    total = 0
    for index in range(len(TREASURES)):
        if state["collected"][index]:
            total += TREASURES[index]["weight"]
    return total


def visited_count(state):
    total = 0
    for count in state["visits"]:
        if count > 0:
            total += 1
    return total


def site_state(state, index):
    if state["current"] == index:
        return "CURRENT"
    if state["visits"][index] > 0:
        return "VISITED"
    return "UNSEEN"


def treasure_state(state, index):
    if state["collected"][index]:
        return "COLLECTED"
    if state["revealed"][index]:
        return "REVEALED"
    return "HIDDEN"


def available_count(state, site_index):
    total = 0
    for index in range(len(TREASURES)):
        if TREASURES[index]["site"] == SITES[site_index]["id"]:
            if state["revealed"][index] and not state["collected"][index]:
                total += 1
    return total


def snapshot_state(state):
    return {
        "oxygen": state["oxygen"],
        "current": state["current"],
        "score": state["score"],
        "ops": state["ops"],
        "dives": state["dives"],
        "scans": state["scans"],
        "visits": state["visits"][:],
        "revealed": state["revealed"][:],
        "collected": state["collected"][:],
    }


def restore_state(state, snapshot):
    state["oxygen"] = snapshot["oxygen"]
    state["current"] = snapshot["current"]
    state["score"] = snapshot["score"]
    state["ops"] = snapshot["ops"]
    state["dives"] = snapshot["dives"]
    state["scans"] = snapshot["scans"]
    state["visits"] = snapshot["visits"][:]
    state["revealed"] = snapshot["revealed"][:]
    state["collected"] = snapshot["collected"][:]
