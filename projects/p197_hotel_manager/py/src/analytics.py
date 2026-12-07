"""Aggregate statistics and compact state reporting."""

from store import ROOM_OCC, BOOK_PENDING, BOOK_OPEN, BOOK_CLOSED
from query import open_booking_count, pending_booking_count, closed_booking_count


def total_wages(hotel):
    total = 0
    for member in hotel.staff:
        total += member["wage"]
    return total


def average_rating_x100(hotel):
    total = 0
    count = 0
    for booking in hotel.bookings:
        if booking["state"] != BOOK_CLOSED:
            continue
        if booking["rating"] <= 0:
            continue
        total += booking["rating"]
        count += 1
    if count == 0:
        return 0
    return (total * 100) // count


def median_rating_x100(hotel):
    values = []
    for booking in hotel.bookings:
        if booking["state"] != BOOK_CLOSED:
            continue
        if booking["rating"] <= 0:
            continue
        values.append(booking["rating"])
    if not values:
        return 0
    values.sort()
    n = len(values)
    mid = n // 2
    if n % 2 == 1:
        return values[mid] * 100
    return (values[mid - 1] + values[mid]) * 100 // 2


def occupancy_pct(hotel):
    if len(hotel.rooms) == 0:
        return 0
    return (hotel.occupied_count() * 100) // len(hotel.rooms)


def total_nights(hotel):
    total = 0
    for booking in hotel.bookings:
        if booking["state"] == BOOK_CLOSED:
            total += booking["nights"]
    return total


def do_stats(hotel):
    line = (
        "STATS rooms=" + str(len(hotel.rooms))
        + " occupied=" + str(hotel.occupied_count())
        + " revenue=" + str(hotel.revenue)
        + " bookings=" + str(len(hotel.bookings))
        + " pending=" + str(pending_booking_count(hotel))
        + " open=" + str(open_booking_count(hotel))
        + " closed=" + str(closed_booking_count(hotel))
        + " rating=" + str(average_rating_x100(hotel))
        + " median=" + str(median_rating_x100(hotel))
        + " occ=" + str(occupancy_pct(hotel))
        + " nights=" + str(total_nights(hotel))
        + " staff=" + str(len(hotel.staff))
        + " wages=" + str(total_wages(hotel))
    )
    return [line]


def free_room_count(hotel):
    total = 0
    for room in hotel.rooms:
        if room["state"] != ROOM_OCC:
            total += 1
    return total


def do_state(hotel, history):
    line = (
        "STATE rooms=" + str(len(hotel.rooms))
        + " free=" + str(free_room_count(hotel))
        + " pending=" + str(pending_booking_count(hotel))
        + " open=" + str(open_booking_count(hotel))
        + " revenue=" + str(hotel.revenue)
        + " capital=" + str(hotel.capital)
        + " staff=" + str(len(hotel.staff))
        + " undo=" + str(history.depth())
        + " last=" + str(history.last_label())
    )
    return [line]
