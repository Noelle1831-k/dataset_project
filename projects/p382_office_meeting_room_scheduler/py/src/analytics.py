"""Integer aggregate statistics and report formatting."""

from ranking import ranked_rooms


def collect_stats(store):
    rooms = store.room_count()
    bookings = store.booking_count()
    minutes = 0
    revenue = 0
    durations = []
    for booking in store.active_bookings():
        duration = booking.end - booking.start
        durations.append(duration)
        minutes += duration
        revenue += booking.price
    if bookings > 0:
        average = minutes // bookings
    else:
        average = 0
    median = median_duration(durations)
    if rooms > 0:
        utilization = (minutes * 10000) // (rooms * 1440)
    else:
        utilization = 0
    best = ranked_rooms(store, 1)
    busiest = best[0]["room_id"] if len(best) > 0 else -1
    return {
        "rooms": rooms,
        "bookings": bookings,
        "minutes": minutes,
        "revenue": revenue,
        "average": average,
        "median": median,
        "busiest": busiest,
        "utilization": utilization,
    }


def median_duration(durations):
    if len(durations) == 0:
        return 0
    ordered = sorted(durations)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def format_stats(stats):
    return "OK STATS %d %d %d %d %d %d %d %d" % (
        stats["rooms"],
        stats["bookings"],
        stats["minutes"],
        stats["revenue"],
        stats["average"],
        stats["median"],
        stats["busiest"],
        stats["utilization"],
    )
