"""Domain entities, constants, and invariant helpers for office events."""

STATUS_VALUES = ("no", "wait", "yes")
STATUS_RANK = {"no": 0, "wait": 1, "yes": 2}
MAX_CAPACITY = 100000
MAX_ROLLBACK = 200


def status_rank(value):
    """Map a status token to its stable ordinal; unknown is -1."""
    return STATUS_RANK.get(value, -1)


def make_event(event_id, capacity, sequence):
    """Build an empty event with a creation sequence for stable ties."""
    return {"id": event_id, "capacity": capacity, "seq": sequence, "guests": {}}


def clone_event(event):
    """Deep-copy the mutable reservation map for journal snapshots."""
    if event is None:
        return None
    return {
        "id": event["id"],
        "capacity": event["capacity"],
        "seq": event["seq"],
        "guests": dict(event["guests"]),
    }


def reservation_counts(event):
    """Return confirmed, declined, waitlisted, and total counts."""
    yes = 0
    no = 0
    wait = 0
    for status in event["guests"].values():
        if status == "yes":
            yes += 1
        elif status == "no":
            no += 1
        else:
            wait += 1
    return {"yes": yes, "no": no, "wait": wait, "total": len(event["guests"])}


def rate_bp(numerator, denominator):
    """Non-negative integer basis points with a zero-denominator guard."""
    if denominator <= 0:
        return 0
    return (numerator * 10000) // denominator


def confirmed_full(event):
    """True when the number of yes responses reaches capacity."""
    return reservation_counts(event)["yes"] >= event["capacity"]
