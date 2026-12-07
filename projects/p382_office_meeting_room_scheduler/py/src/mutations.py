"""State transitions with complete up-front validation."""


def validate_interval(start, end):
    if start < 0 or end < 0 or start >= end or end > 1440:
        return "TIME"
    return None


def price_for(rate, duration):
    return (rate * duration) // 60


def overlapping_booking(store, room_id, start, end, ignore_id=-1):
    for booking in store.room_bookings(room_id):
        if booking.booking_id == ignore_id:
            continue
        if booking.start < end and start < booking.end:
            return booking
    return None


def room_command(store, room_id, capacity, rate):
    if room_id <= 0 or capacity < 1 or capacity > 1000:
        return {"error": "RANGE", "action": None, "line": None}
    if rate < 0 or rate > 100000:
        return {"error": "RANGE", "action": None, "line": None}
    existing = store.room(room_id)
    if existing is not None:
        for booking in store.room_bookings(room_id):
            if booking.attendees > capacity:
                return {"error": "CAPACITY", "action": None, "line": None}
        existing.capacity = capacity
        existing.rate = rate
        kind = "UPDATE"
    else:
        from store import Room

        store.put_room(Room(room_id, capacity, rate))
        kind = "NEW"
    line = "OK ROOM %d %d %d %s" % (room_id, capacity, rate, kind)
    return {"error": None, "action": "ROOM", "line": line}


def book_command(store, booking_id, room_id, start, end, attendees):
    if booking_id <= 0 or attendees <= 0:
        return {"error": "RANGE", "action": None, "line": None}
    if store.booking(booking_id) is not None:
        return {"error": "DUP_BOOKING", "action": None, "line": None}
    room = store.room(room_id)
    if room is None:
        return {"error": "ROOM_NOT_FOUND", "action": None, "line": None}
    time_error = validate_interval(start, end)
    if time_error is not None:
        return {"error": time_error, "action": None, "line": None}
    if attendees > room.capacity:
        return {"error": "CAPACITY", "action": None, "line": None}
    if overlapping_booking(store, room_id, start, end) is not None:
        return {"error": "OVERLAP", "action": None, "line": None}
    from store import Booking

    value = price_for(room.rate, end - start)
    store.put_booking(Booking(booking_id, room_id, start, end, attendees, value))
    line = "OK BOOK %d %d %d %d %d" % (
        booking_id,
        room_id,
        start,
        end,
        value,
    )
    return {"error": None, "action": "BOOK", "line": line}


def cancel_command(store, booking_id):
    if booking_id <= 0:
        return {"error": "RANGE", "action": None, "line": None}
    if store.booking(booking_id) is None:
        return {"error": "BOOKING_NOT_FOUND", "action": None, "line": None}
    store.remove_booking(booking_id)
    return {
        "error": None,
        "action": "CANCEL",
        "line": "OK CANCEL %d" % booking_id,
    }


def move_command(store, booking_id, room_id, start, end):
    if booking_id <= 0:
        return {"error": "RANGE", "action": None, "line": None}
    booking = store.booking(booking_id)
    if booking is None:
        return {"error": "BOOKING_NOT_FOUND", "action": None, "line": None}
    room = store.room(room_id)
    if room is None:
        return {"error": "ROOM_NOT_FOUND", "action": None, "line": None}
    time_error = validate_interval(start, end)
    if time_error is not None:
        return {"error": time_error, "action": None, "line": None}
    if booking.attendees > room.capacity:
        return {"error": "CAPACITY", "action": None, "line": None}
    if overlapping_booking(store, room_id, start, end, booking_id) is not None:
        return {"error": "OVERLAP", "action": None, "line": None}
    value = price_for(room.rate, end - start)
    booking.room_id = room_id
    booking.start = start
    booking.end = end
    booking.price = value
    line = "OK MOVE %d %d %d %d %d" % (
        booking_id,
        room_id,
        start,
        end,
        value,
    )
    return {"error": None, "action": "MOVE", "line": line}
