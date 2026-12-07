"""Deterministic target selection and multi-key sniper ranking."""

from analytics import acc_bps


def distance_to(unit, enemy):
    """Manhattan distance on the defense grid."""
    dx = unit.x - enemy.x
    if dx < 0:
        dx = -dx
    dy = unit.y - enemy.y
    if dy < 0:
        dy = -dy
    return dx + dy


def select_target(state, unit):
    """Nearest in-range enemy; ties resolve to the lowest enemy id."""
    best = None
    best_dist = 0
    for enemy in state.enemies:
        dist = distance_to(unit, enemy)
        if dist > unit.reach:
            continue
        if best is None:
            best = enemy
            best_dist = dist
            continue
        if dist < best_dist or (dist == best_dist and enemy.id < best.id):
            best = enemy
            best_dist = dist
    return best


def top_units(state, k):
    """Rank units by kills desc, accuracy desc, then identifier asc."""
    ranked = []
    for unit in state.units:
        ranked.append(unit)
    i = 1
    while i < len(ranked):
        cur = ranked[i]
        j = i - 1
        while j >= 0:
            prev = ranked[j]
            if prev.kills > cur.kills:
                break
            if prev.kills == cur.kills:
                pa = acc_bps(prev)
                ca = acc_bps(cur)
                if pa > ca:
                    break
                if pa == ca and prev.id < cur.id:
                    break
            ranked[j + 1] = prev
            j -= 1
        ranked[j + 1] = cur
        i += 1
    return ranked[:k]


def top_lines(state, k):
    """Render the TOP report block."""
    lines = ["TOP %d" % k]
    picked = top_units(state, k)
    index = 1
    for unit in picked:
        lines.append("RANK %d %s KILLS=%d ACC=%d POWER=%d" % (
            index, unit.id, unit.kills, acc_bps(unit), unit.power))
        index += 1
    return lines
