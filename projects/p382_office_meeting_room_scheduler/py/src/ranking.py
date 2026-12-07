"""Deterministic room ranking by utilization, revenue, and identifier."""


def ranked_rooms(store, limit):
    rows = []
    for room_id in store.rooms:
        usage = _usage(store, room_id)
        rows.append(
            {
                "room_id": room_id,
                "minutes": usage["minutes"],
                "revenue": usage["revenue"],
                "bookings": usage["bookings"],
            }
        )
    rows.sort(key=lambda row: (-row["minutes"], -row["revenue"], row["room_id"]))
    if limit < len(rows):
        return rows[:limit]
    return rows


def _usage(store, room_id):
    minutes = 0
    revenue = 0
    count = 0
    for booking in store.room_bookings(room_id):
        minutes += booking.end - booking.start
        revenue += booking.price
        count += 1
    return {"minutes": minutes, "revenue": revenue, "bookings": count}


def format_rank(rows):
    lines = ["OK RANK %d" % len(rows)]
    position = 0
    for row in rows:
        position += 1
        lines.append(
            "R %d %d %d %d %d"
            % (
                position,
                row["room_id"],
                row["minutes"],
                row["bookings"],
                row["revenue"],
            )
        )
    return lines
