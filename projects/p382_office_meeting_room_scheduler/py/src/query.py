"""Range filtering and per-room utilization scans."""


def intersects(booking, start, end):
    return booking.start < end and start < booking.end


def query_bookings(store, room_id, start, end):
    selected = []
    for booking in store.room_bookings(room_id):
        if intersects(booking, start, end):
            selected.append(booking)
    selected.sort(key=lambda item: (item.start, item.booking_id))
    return selected


def room_usage(store, room_id):
    minutes = 0
    revenue = 0
    count = 0
    for booking in store.room_bookings(room_id):
        minutes += booking.end - booking.start
        revenue += booking.price
        count += 1
    return {"minutes": minutes, "revenue": revenue, "bookings": count}


def format_query(bookings):
    lines = ["OK QUERY %d" % len(bookings)]
    for booking in bookings:
        lines.append(
            "B %d %d %d %d %d"
            % (
                booking.booking_id,
                booking.start,
                booking.end,
                booking.attendees,
                booking.price,
            )
        )
    return lines


def all_room_usages(store):
    rows = []
    for room_id in store.rooms:
        usage = room_usage(store, room_id)
        rows.append((room_id, usage))
    return rows
