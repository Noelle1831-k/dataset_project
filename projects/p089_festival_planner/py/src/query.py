"""Slot listing, genre filtering and state reporting."""

from store import SLOT_COUNT


def list_lines(state, genre):
    if not state.initialized:
        return ["ERR E_STATE"]
    rows = state.sorted_by_slot(genre)
    lines = ["LIST " + str(len(rows))]
    for booking in rows:
        lines.append("slot=" + str(booking.slot) + " id=" + booking.id
                     + " genre=" + booking.genre + " fee=" + str(booking.fee)
                     + " draw=" + str(booking.draw) + " value=" + str(booking.value()))
    return lines


def state_line(state):
    if not state.initialized:
        return "STATE initialized=0"
    return ("STATE initialized=1 day=" + str(state.day) + " budget=" + str(state.budget)
            + " price=" + str(state.price_cents) + " rep=" + str(state.reputation)
            + " bookings=" + str(state.count()) + " tickets=" + str(state.tickets)
            + " revenue_cents=" + str(state.revenue_cents)
            + " spent=" + str(state.spent) + " slots=" + str(SLOT_COUNT))


def free_slots(state):
    used = []
    for booking in state.bookings:
        used.append(booking.slot)
    free = []
    for slot in range(1, SLOT_COUNT + 1):
        if slot not in used:
            free.append(slot)
    return free


def genre_filter(state, genre):
    rows = []
    for booking in state.bookings:
        if booking.genre == genre:
            rows.append(booking)
    return rows
