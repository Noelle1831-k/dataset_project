"""Core hotel entity containers and lookup indexes."""

ROOM_FREE = "FREE"
ROOM_OCC = "OCC"

BOOK_PENDING = "PEND"
BOOK_OPEN = "OPEN"
BOOK_CLOSED = "CLOSED"

CLASS_MULT = {"STD": 100, "SUP": 160, "DLX": 240}


def make_room(rid, klass, base):
    return {"id": rid, "class": klass, "base": base, "state": ROOM_FREE, "booking": None}


def make_booking(bid, rid, nights, guest, price):
    return {
        "id": bid,
        "room": rid,
        "nights": nights,
        "guest": guest,
        "price": price,
        "state": BOOK_PENDING,
        "rating": 0,
    }


class Hotel:
    """All mutable hotel state plus string-keyed lookup indexes."""

    def __init__(self):
        self.reset(0, 0)

    def reset(self, room_count, capital):
        self.capital = capital
        self.revenue = 0
        self.guests = 0
        self.staff = []
        self.rooms = []
        self.bookings = []
        self.next_booking = 1
        for i in range(room_count):
            rid = "R" + str(i + 1)
            self.rooms.append(make_room(rid, "STD", 100))

    def find_room(self, rid):
        for room in self.rooms:
            if room["id"] == rid:
                return room
        return None

    def find_booking(self, bid):
        for booking in self.bookings:
            if booking["id"] == bid:
                return booking
        return None

    def find_staff(self, name):
        for member in self.staff:
            if member["name"] == name:
                return member
        return None

    def room_index(self, rid):
        idx = 0
        while idx < len(self.rooms):
            if self.rooms[idx]["id"] == rid:
                return idx
            idx += 1
        return -1

    def booking_index(self, bid):
        idx = 0
        while idx < len(self.bookings):
            if self.bookings[idx]["id"] == bid:
                return idx
            idx += 1
        return -1

    def occupied_count(self):
        total = 0
        for room in self.rooms:
            if room["state"] == ROOM_OCC:
                total += 1
        return total

    def nightly_price(self, room):
        mult = CLASS_MULT[room["class"]]
        return (room["base"] * mult) // 100
