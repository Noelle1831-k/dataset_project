"""Aggregate statistics and report formatting for MealBox."""

import query
import ranking
import store

SLOT_MIN = 1
SLOT_MAX = 6


def confirmed_revenue(state):
    total = 0
    for box in ranking.confirmed_boxes(state):
        total += box["total"]
    return total


def average_ticket(revenue, confirmed):
    """Integer floor average, guarded against a zero denominator."""
    if confirmed <= 0:
        return 0
    return revenue // confirmed


def top_dish_id(state):
    """Most picked dish across confirmed boxes; ties resolve to smaller id."""
    counts = {}
    for box in ranking.confirmed_boxes(state):
        for dish_id in box["picks"]:
            if dish_id in counts:
                counts[dish_id] += 1
            else:
                counts[dish_id] = 1
    best = 0
    best_count = 0
    for dish_id in sorted(counts.keys()):
        if counts[dish_id] > best_count:
            best_count = counts[dish_id]
            best = dish_id
    return best


def slot_histogram(state):
    slots = [0] * (SLOT_MAX + 1)
    slots = ranking.slot_load(state, slots)
    return slots


def summary_lines(state):
    """Build the three STATS lines shared by every language port."""
    counts = query.status_counts(state)
    revenue = confirmed_revenue(state)
    average = average_ticket(revenue, counts[store.STATUS_CONFIRMED])
    picks = query.box_pick_total(state, store.STATUS_CONFIRMED)
    lines = []
    lines.append("STATS boxes=%d open=%d confirmed=%d cancelled=%d" % (
        len(state["boxes"]), counts[0], counts[1], counts[2]))
    lines.append("STATS dishes=%d revenue=%d avg=%d top=%d picks=%d" % (
        len(state["dishes"]), revenue, average, top_dish_id(state), picks))
    slots = slot_histogram(state)
    parts = []
    for slot in range(SLOT_MIN, SLOT_MAX + 1):
        parts.append("%d:%d" % (slot, slots[slot]))
    lines.append("SLOTS " + ",".join(parts))
    return lines
