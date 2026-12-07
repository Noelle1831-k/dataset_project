"""Filtering, listing and single-entity lookup queries."""

from store import ROOM_OCC, BOOK_CLOSED, BOOK_OPEN, BOOK_PENDING

ROOM_STATE_TEXT = {"FREE": "free", "OCC": "occupied"}
BOOK_STATE_TEXT = {"PEND": "pending", "OPEN": "open", "CLOSED": "closed"}


def room_line(room):
    state = ROOM_STATE_TEXT.get(room["state"], "free")
    return "ROOM " + room["id"] + " " + room["class"] + " " + str(room["base"]) + " " + state


def booking_line(booking):
    state = BOOK_STATE_TEXT.get(booking["state"], "pending")
    return (
        "BOOKING "
        + booking["id"]
        + " "
        + booking["room"]
        + " "
        + str(booking["nights"])
        + " "
        + booking["guest"]
        + " "
        + state
        + " "
        + str(booking["rating"])
    )


def staff_line(member):
    return "STAFF " + member["name"] + " " + str(member["wage"])


def list_rooms(hotel):
    lines = ["ROOMS " + str(len(hotel.rooms))]
    for room in hotel.rooms:
        lines.append(room_line(room))
    return lines


def list_bookings(hotel):
    lines = ["BOOKINGS " + str(len(hotel.bookings))]
    for booking in hotel.bookings:
        lines.append(booking_line(booking))
    return lines


def list_staff(hotel):
    lines = ["STAFFS " + str(len(hotel.staff))]
    for member in hotel.staff:
        lines.append(staff_line(member))
    return lines


def filter_rooms(hotel, state):
    picked = []
    for room in hotel.rooms:
        if room["state"] == state:
            picked.append(room)
    return picked


def active_bookings(hotel):
    busy = []
    for booking in hotel.bookings:
        if booking["state"] == BOOK_OPEN:
            busy.append(booking)
    if not busy:
        return busy
    order = [b["id"] for b in busy]
    order.sort()
    return [b for b in busy]


def open_booking_count(hotel):
    total = 0
    for booking in hotel.bookings:
        if booking["state"] == BOOK_OPEN:
            total += 1
    return total


def pending_booking_count(hotel):
    total = 0
    for booking in hotel.bookings:
        if booking["state"] == BOOK_PENDING:
            total += 1
    return total


def occupied_rooms(hotel):
    return filter_rooms(hotel, ROOM_OCC)


def closed_booking_count(hotel):
    total = 0
    for booking in hotel.bookings:
        if booking["state"] == BOOK_CLOSED:
            total += 1
    return total


def do_query(hotel, tokens):
    if len(tokens) == 2 and tokens[1] == "rooms":
        return list_rooms(hotel)
    if len(tokens) == 2 and tokens[1] == "bookings":
        return list_bookings(hotel)
    if len(tokens) == 2 and tokens[1] == "staff":
        return list_staff(hotel)
    if len(tokens) == 2 and tokens[1] == "occupied":
        lines = ["OCCUPIED " + str(len(occupied_rooms(hotel)))]
        for room in occupied_rooms(hotel):
            lines.append(room_line(room))
        return lines
    if len(tokens) == 2 and tokens[1] == "active":
        busy = active_bookings(hotel)
        lines = ["ACTIVE " + str(len(busy))]
        for booking in busy:
            lines.append(booking_line(booking))
        return lines
    if len(tokens) == 3 and tokens[1] == "room":
        room = hotel.find_room(tokens[2])
        if room is None:
            return ["ERR ROOM"]
        return [room_line(room)]
    if len(tokens) == 3 and tokens[1] == "booking":
        booking = hotel.find_booking(tokens[2])
        if booking is None:
            return ["ERR BOOKING"]
        return [booking_line(booking)]
    if len(tokens) == 3 and tokens[1] == "staff":
        member = hotel.find_staff(tokens[2])
        if member is None:
            return ["ERR STAFF"]
        return [staff_line(member)]
    return ["ERR ARG"]
