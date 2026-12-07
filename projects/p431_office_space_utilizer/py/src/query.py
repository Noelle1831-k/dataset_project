"""Filtering, range scans and predicate matching over room collections."""

import parser


def aggregate(rooms):
    occupancy = 0
    capacity = 0
    for room in rooms:
        occupancy += room.occupancy
        capacity += room.capacity
    if capacity <= 0:
        return occupancy, capacity, 0
    return occupancy, capacity, (occupancy * 10000) // capacity


def zone_rooms(store, zone):
    if not parser.valid_name(zone):
        return None
    picked = []
    for room in store.rooms():
        if room.zone == zone:
            picked.append(room)
    if len(picked) == 0:
        return None
    return picked


def scope_line(store, parts):
    rooms = store.rooms()
    scope = "ALL"
    if len(parts) == 2:
        scope = parts[1]
        rooms = zone_rooms(store, scope)
        if rooms is None:
            return "ERR NOTFOUND"
    elif len(parts) != 1:
        return "ERR ARG"
    occupancy, capacity, bps = aggregate(rooms)
    return "UTIL " + scope + " " + str(occupancy) + " " + str(capacity) + " " + str(bps)


def threshold(parts):
    if len(parts) != 2:
        return None, "ERR ARG"
    value = parser.parse_int(parts[1], 0, 10000)
    if value is None:
        return None, "ERR RANGE"
    return value, None


def over_rooms(store, parts):
    limit, err = threshold(parts)
    if err is not None:
        return err
    hits = []
    for room in store.rooms():
        score = room.bps()
        if score >= limit:
            hits.append((room, score))
    hits.sort(key=lambda pair: (-pair[1], pair[0].id))
    lines = ["OVER " + str(len(hits))]
    for room, score in hits:
        lines.append(room.id + " " + str(score))
    return "\n".join(lines)


def zone_line(store, parts):
    if len(parts) != 2:
        return "ERR ARG"
    zone = parts[1]
    rooms = zone_rooms(store, zone)
    if rooms is None:
        return "ERR NOTFOUND"
    lines = ["ZONE " + zone + " " + str(len(rooms))]
    for room in rooms:
        lines.append(room.id + " " + str(room.capacity) + " " + str(room.occupancy))
    return "\n".join(lines)
