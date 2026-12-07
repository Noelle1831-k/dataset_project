"""State transitions for rooms, bookings and staff with invariant checks."""

from parser import parse_class, parse_name, parse_uint, parse_int_range
from store import make_room, make_booking, ROOM_FREE, ROOM_OCC, BOOK_PENDING, BOOK_OPEN

MAX_ROOMS = 40
MAX_BOOKINGS = 200
MAX_STAFF = 20


def _ok(detail):
    return "OK " + detail


def do_init(hotel, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    rooms = parse_int_range(tokens[1], 0, MAX_ROOMS)
    capital = parse_int_range(tokens[2], 0, 1000000)
    if rooms is None or capital is None:
        return "ERR ARG"
    hotel.reset(rooms, capital)
    history.clear()
    return _ok("init rooms=" + str(rooms) + " capital=" + str(capital))


def do_addroom(hotel, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    klass = parse_class(tokens[1])
    base = parse_int_range(tokens[2], 10, 500)
    if klass is None:
        return "ERR CLASS"
    if base is None:
        return "ERR ARG"
    if len(hotel.rooms) >= MAX_ROOMS:
        return "ERR LIMIT"
    if hotel.capital < 50:
        return "ERR FUNDS"
    rid = "R" + str(len(hotel.rooms) + 1)
    history.record(hotel, "ADDROOM " + rid)
    hotel.capital -= 50
    hotel.rooms.append(make_room(rid, klass, base))
    return _ok("room " + rid + " " + klass + " " + str(base))


def do_book(hotel, history, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    rid = tokens[1]
    nights = parse_int_range(tokens[2], 1, 30)
    guest = parse_name(tokens[3])
    if nights is None or guest is None:
        return "ERR ARG"
    room = hotel.find_room(rid)
    if room is None:
        return "ERR ROOM"
    if room["booking"] is not None or room["state"] == ROOM_OCC:
        return "ERR BUSY"
    if len(hotel.bookings) >= MAX_BOOKINGS:
        return "ERR LIMIT"
    bid = "B" + str(hotel.next_booking)
    price = hotel.nightly_price(room)
    history.record(hotel, "BOOK " + bid)
    hotel.next_booking += 1
    room["booking"] = bid
    hotel.bookings.append(make_booking(bid, rid, nights, guest, price))
    return _ok("booking " + bid + " room " + rid + " price " + str(price))


def do_checkin(hotel, history, tokens):
    if len(tokens) != 2:
        return "ERR ARG"
    booking = hotel.find_booking(tokens[1])
    if booking is None:
        return "ERR BOOKING"
    if booking["state"] != BOOK_PENDING:
        return "ERR STATE"
    room = hotel.find_room(booking["room"])
    if room is None:
        return "ERR ROOM"
    history.record(hotel, "CHECKIN " + booking["id"])
    booking["state"] = BOOK_OPEN
    room["state"] = ROOM_OCC
    hotel.guests += 1
    return _ok("checkin " + booking["id"] + " room " + booking["room"])


def do_checkout(hotel, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    booking = hotel.find_booking(tokens[1])
    rating = parse_int_range(tokens[2], 1, 5)
    if booking is None:
        return "ERR BOOKING"
    if rating is None:
        return "ERR RATING"
    if booking["state"] != BOOK_OPEN:
        return "ERR STATE"
    room = hotel.find_room(booking["room"])
    amount = booking["nights"] * booking["price"]
    history.record(hotel, "CHECKOUT " + booking["id"])
    booking["state"] = "CLOSED"
    booking["rating"] = rating
    hotel.revenue += amount
    if room is not None:
        room["state"] = ROOM_FREE
        room["booking"] = None
    return _ok("checkout " + booking["id"] + " amount " + str(amount))


def do_price(hotel, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    room = hotel.find_room(tokens[1])
    base = parse_int_range(tokens[2], 10, 500)
    if room is None:
        return "ERR ROOM"
    if base is None:
        return "ERR ARG"
    history.record(hotel, "PRICE " + room["id"])
    room["base"] = base
    return _ok("price " + room["id"] + " " + str(base))


def do_staff(hotel, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    name = parse_name(tokens[1])
    wage = parse_int_range(tokens[2], 10, 400)
    if name is None or wage is None:
        return "ERR ARG"
    if hotel.find_staff(name) is not None:
        return "ERR DUP"
    if len(hotel.staff) >= MAX_STAFF:
        return "ERR LIMIT"
    history.record(hotel, "STAFF " + name)
    hotel.staff.append({"name": name, "wage": wage})
    hotel.capital -= wage
    return _ok("staff " + name + " " + str(wage))
