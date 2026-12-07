"""Aggregate space statistics and integer report formatting."""

import query

HOT_BPS = 9000


def median_occupancy(rooms):
    if len(rooms) == 0:
        return 0
    values = sorted([room.occupancy for room in rooms])
    slot = (len(values) - 1) // 2
    return values[slot]


def hot_count(rooms):
    hot = 0
    for room in rooms:
        if room.bps() >= HOT_BPS:
            hot += 1
    return hot


def total_area(rooms):
    area = 0
    for room in rooms:
        area += room.area
    return area


def stats_line(store):
    rooms = store.rooms()
    occupancy, capacity, bps = query.aggregate(rooms)
    area = total_area(rooms)
    count = len(rooms)
    mean = 0
    if count > 0:
        mean = (occupancy * 10000) // count
    median = median_occupancy(rooms)
    hot = hot_count(rooms)
    idle = capacity - occupancy
    return (
        "STATS rooms=" + str(count)
        + " cap=" + str(capacity)
        + " occ=" + str(occupancy)
        + " area=" + str(area)
        + " util=" + str(bps)
        + " mean_occ=" + str(mean)
        + " median_occ=" + str(median)
        + " hot=" + str(hot)
        + " idle=" + str(idle)
    )
