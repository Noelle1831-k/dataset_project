"""Aggregate statistics and human readable risk banding."""

import query


def level_for(value):
    if value >= 8000:
        return "SEVERE"
    if value >= 6000:
        return "HIGH"
    if value >= 4000:
        return "MODERATE"
    if value >= 2000:
        return "LIGHT"
    return "CLEAR"


def totals(rows):
    vehicles = 0
    speeds = 0
    occ = 0
    for hour, slot in rows:
        vehicles += slot[0]
        speeds += slot[1]
        occ += slot[2]
    return vehicles, speeds, occ


def busiest_hour(rows):
    hour = -1
    peak = -1
    for stamp, slot in rows:
        if slot[0] > peak:
            peak = slot[0]
            hour = stamp
    return hour


def cmd_stats(store, tokens):
    seg, err = query.find(store, tokens[1])
    if err is not None:
        return err
    rows = query.observed_hours(seg)
    count = len(rows)
    if count == 0:
        return "STATS %d 0 0 0 -1 0" % seg.sid
    vehicles, speeds, occ = totals(rows)
    peak = busiest_hour(rows)
    mean_speed = speeds // count
    mean_occ = occ // count
    return "STATS %d %d %d %d %d %d" % (seg.sid, count, vehicles, mean_speed, peak, mean_occ)
