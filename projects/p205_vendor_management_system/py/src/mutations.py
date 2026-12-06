"""State transitions for vendor creation, update, deletion and reviews."""

from parser import MAX_SCORE

ALERT_SCORE = 500
ALERT_SPEND = 5000000


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def add_vendor(store, vendor):
    store.put(vendor)
    return vendor["id"]


def update_vendor(store, vid, field, value):
    vendor = store.get(vid)
    if vendor is None:
        return False
    vendor[field] = value
    return True


def delete_vendor(store, vid):
    return store.remove(vid)


def review_vendor(store, vid, delta):
    vendor = store.get(vid)
    if vendor is None:
        return None
    updated = clamp(vendor["score"] + delta, 0, MAX_SCORE)
    vendor["score"] = updated
    return updated


def is_alert(vendor):
    if vendor["score"] < ALERT_SCORE:
        return True
    if vendor["spend"] > ALERT_SPEND:
        return True
    return False
