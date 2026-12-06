"""State transitions for sources, targets and revenue bookings."""

from parser import MAX_MAGNITUDE, parse_non_negative, parse_positive, valid_category, valid_id
from store import MAX_SOURCES


def _target_of(store, sid):
    source = store.get(sid)
    if source is None:
        return None
    return source["target"]


def apply_source(store, sid, category, target_text):
    """Create a source or overwrite its category and target in place."""
    if not valid_id(sid):
        return "ERR ID"
    if not valid_category(category):
        return "ERR CAT"
    target = parse_non_negative(target_text)
    if target is None:
        return "ERR RANGE"
    if store.has(sid):
        source = store.get(sid)
        store.push({
            "kind": "update",
            "op": "SOURCE",
            "id": sid,
            "category": source["category"],
            "target": source["target"],
        })
        source["category"] = category
        source["target"] = target
        return None
    if store.size() >= MAX_SOURCES:
        return "ERR STATE"
    store.create(sid, category)
    store.get(sid)["target"] = target
    store.push({"kind": "create", "op": "SOURCE", "id": sid})
    return None


def apply_target(store, sid, target_text):
    """Change the target of an existing source only."""
    if not valid_id(sid):
        return "ERR ID"
    target = parse_non_negative(target_text)
    if target is None:
        return "ERR RANGE"
    if not store.has(sid):
        return "ERR MISS"
    store.push({"kind": "target", "op": "TARGET", "id": sid, "target": _target_of(store, sid)})
    store.get(sid)["target"] = target
    return None


def apply_book(store, sid, amount_text):
    """Record positive revenue against a source."""
    if not valid_id(sid):
        return "ERR ID"
    amount = parse_positive(amount_text)
    if amount is None:
        return "ERR RANGE"
    source = store.get(sid)
    if source is None:
        return "ERR MISS"
    if source["total"] + amount > MAX_MAGNITUDE:
        return "ERR RANGE"
    store.push({"kind": "book", "op": "BOOK", "id": sid, "amount": amount, "count": 1})
    source["total"] += amount
    source["count"] += 1
    return None


def apply_unbook(store, sid, amount_text):
    """Reverse booked revenue, never dropping the booking count below zero."""
    if not valid_id(sid):
        return "ERR ID"
    amount = parse_positive(amount_text)
    if amount is None:
        return "ERR RANGE"
    source = store.get(sid)
    if source is None:
        return "ERR MISS"
    if amount > source["total"]:
        return "ERR STATE"
    delta = 1 if source["count"] > 0 else 0
    store.push({"kind": "unbook", "op": "UNBOOK", "id": sid, "amount": amount, "count": delta})
    source["total"] -= amount
    source["count"] -= delta
    return None
