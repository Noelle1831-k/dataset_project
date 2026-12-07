"""Deterministic multi-key ranking of booked artists."""


def rank_key(booking):
    return (-booking.value(), -booking.draw, booking.id)


def ranked(state):
    return sorted(state.bookings, key=rank_key)


def top_lines(state, k):
    if not state.initialized:
        return ["ERR E_STATE"]
    ordered = ranked(state)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    lines = ["TOP " + str(limit)]
    index = 0
    rank = 1
    while index < limit:
        booking = ordered[index]
        lines.append("rank=" + str(rank) + " id=" + booking.id
                     + " value=" + str(booking.value()) + " draw=" + str(booking.draw)
                     + " slot=" + str(booking.slot))
        index += 1
        rank += 1
    return lines


def best_value(state):
    if len(state.bookings) == 0:
        return None
    return ranked(state)[0]


def value_buckets(state):
    buckets = {}
    for booking in state.bookings:
        score = booking.value()
        band = score // 1000
        buckets[band] = buckets.get(band, 0) + 1
    return buckets


def compare_pair(left, right):
    """Return a negative/zero/positive comparison using the ranking keys."""
    left_key = rank_key(left)
    right_key = rank_key(right)
    if left_key < right_key:
        return -1
    if left_key > right_key:
        return 1
    return 0
