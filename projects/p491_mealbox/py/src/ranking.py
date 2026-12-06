"""Deterministic multi-key ranking of confirmed boxes."""

import store

RANK_MIN = 1
RANK_MAX = 1000


def rank_key(box):
    """Total descending, delivery slot ascending, then id ascending."""
    return (-box["total"], box["slot"], box["id"])


def confirmed_boxes(state):
    picked = []
    for box in state["boxes"]:
        if box["status"] == store.STATUS_CONFIRMED:
            picked.append(box)
    return picked


def rank_confirmed(state, limit):
    """Return at most limit positional rows over the confirmed cohort."""
    cohort = confirmed_boxes(state)
    cohort.sort(key=rank_key)
    rows = []
    position = 0
    for box in cohort:
        if position >= limit:
            break
        position += 1
        rows.append("%d %d %d" % (position, box["id"], box["total"]))
    return rows


def slot_load(state, slots):
    """Accumulate confirmed boxes into a caller supplied 1..6 histogram."""
    for box in confirmed_boxes(state):
        slot = box["slot"]
        if slot >= 1 and slot < len(slots):
            slots[slot] += 1
    return slots
