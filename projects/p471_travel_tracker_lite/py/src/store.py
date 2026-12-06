"""In-memory trip container, lookup index and derived status predicates."""

MAX_TRIPS = 64
TODAY = 1000
FLAG_BUDGET = 200000
FLAG_SCORE = 50
FLAG_HORIZON = 14
MAX_DAY = 3650
MAX_BUDGET = 10000000
MAX_SCORE = 100

PAST = "PAST"
FUTURE = "FUTURE"
ACTIVE = "ACTIVE"


def make_store():
    """Fresh engine state: a flat list of trips plus an undo stack."""
    return {"trips": [], "stack": []}


def count_of(store):
    return len(store["trips"])


def find_index(store, tid):
    """Linear scan over the flat container; -1 when absent."""
    idx = 0
    while idx < len(store["trips"]):
        if store["trips"][idx]["id"] == tid:
            return idx
        idx += 1
    return -1


def get_trip(store, tid):
    idx = find_index(store, tid)
    if idx < 0:
        return None
    return store["trips"][idx]


def clone_trip(trip):
    """Detached copy so snapshots never alias live records."""
    return {
        "id": trip["id"],
        "dest": trip["dest"],
        "start": trip["start"],
        "end": trip["end"],
        "budget": trip["budget"],
        "score": trip["score"],
        "acts": list(trip["acts"]),
    }


def add_trip(store, trip):
    if count_of(store) >= MAX_TRIPS:
        return False
    store["trips"].append(trip)
    return True


def remove_at(store, idx):
    if idx < 0 or idx >= count_of(store):
        return False
    del store["trips"][idx]
    return True


def status_of(trip):
    """Classify a trip against the fixed planning day."""
    if trip["end"] < TODAY:
        return PAST
    if trip["start"] > TODAY:
        return FUTURE
    return ACTIVE


def duration_of(trip):
    return trip["end"] - trip["start"] + 1


def days_until(trip):
    return trip["start"] - TODAY


def is_flagged(trip):
    """Attention predicate: overspending, weak score or imminent departure."""
    if trip["budget"] > FLAG_BUDGET:
        return True
    if trip["score"] < FLAG_SCORE:
        return True
    if trip["start"] > TODAY and days_until(trip) <= FLAG_HORIZON:
        return True
    return False


def status_counts(store):
    tally = {PAST: 0, FUTURE: 0, ACTIVE: 0}
    for trip in store["trips"]:
        tally[status_of(trip)] += 1
    return tally
