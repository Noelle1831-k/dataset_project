"""Deterministic speed ranking with exact rational comparisons."""

BASIS = 10000


def speed_bp(leg):
    """Floor of metres per second scaled by 10^4; never floating point."""
    if leg.dur <= 0:
        return 0
    return leg.dist * BASIS // leg.dur


def faster(left, right):
    """True when left outranks right: speed desc, duration asc, id asc."""
    lhs = left.dist * right.dur
    rhs = right.dist * left.dur
    if lhs != rhs:
        return lhs > rhs
    if left.dur != right.dur:
        return left.dur < right.dur
    return left.leg_id < right.leg_id


def order_by_speed(legs):
    """Stable insertion sort so ties keep a deterministic precedence."""
    for i in range(1, len(legs)):
        current = legs[i]
        j = i - 1
        while j >= 0 and faster(current, legs[j]):
            legs[j + 1] = legs[j]
            j -= 1
        legs[j + 1] = current
    return legs


def rank(store, mode, k):
    legs = order_by_speed(store.by_mode(mode))
    taken = min(k, len(legs))
    lines = ["RANK " + str(taken)]
    for pos in range(taken):
        leg = legs[pos]
        lines.append(
            "R %d %d %d %d %d"
            % (pos + 1, leg.leg_id, speed_bp(leg), leg.dist, leg.dur)
        )
    lines.append("END " + str(taken))
    return lines
