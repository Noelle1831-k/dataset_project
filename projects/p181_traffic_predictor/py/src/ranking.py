"""Integer congestion risk model, hourly forecast and top-K ranking."""

from parser import BASE_RISK, FREE_SPEED, parse_bounded
from analytics import level_for
import query

KERNEL_RADIUS = 3


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def exposure(length_m):
    value = (length_m // 500) * 60
    if value > 600:
        value = 600
    return value


def peak_shift(hour):
    if hour >= 7 and hour <= 9:
        return 900
    if hour >= 17 and hour <= 19:
        return 1100
    if hour <= 4:
        return -700
    return 0


def kernel_weight(hour, other):
    delta = hour - other
    if delta < 0:
        delta = -delta
    if delta > 12:
        delta = 24 - delta
    if delta > KERNEL_RADIUS:
        return 0
    return 4 - delta


def obs_risk(seg, slot):
    free = FREE_SPEED[seg.cls]
    vehicles = slot[0]
    speed = slot[1]
    occ = slot[2]
    deficit = 0
    if speed < free:
        deficit = (free - speed) * 10000 // free
    deficit = clamp(deficit, 0, 10000)
    capacity = seg.lanes * 1200
    density = vehicles * 10000 // capacity
    density = clamp(density, 0, 10000)
    value = (occ * 6 + deficit * 3 + density) // 10
    return clamp(value, 0, 10000)


def forecast(seg, hour):
    numerator = 0
    denominator = 0
    other = 0
    while other < 24:
        slot = seg.slot(other)
        if slot is not None:
            weight = kernel_weight(hour, other)
            if weight > 0:
                numerator += weight * obs_risk(seg, slot)
                denominator += weight
        other += 1
    if denominator > 0:
        base = numerator // denominator
    else:
        base = BASE_RISK[seg.cls]
    total = base + exposure(seg.length_m) + peak_shift(hour)
    return clamp(total, 0, 10000)


def peak_risk(seg):
    best = -1
    best_hour = 0
    hour = 0
    while hour < 24:
        value = forecast(seg, hour)
        if value > best:
            best = value
            best_hour = hour
        hour += 1
    return best, best_hour


def comes_first(left, right):
    if left[0] != right[0]:
        return left[0] > right[0]
    return left[1] < right[1]


def order_rows(rows):
    arr = list(rows)
    i = 1
    while i < len(arr):
        cur = arr[i]
        j = i - 1
        while j >= 0 and comes_first(cur, arr[j]):
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = cur
        i += 1
    return arr


def cmd_predict(store, tokens):
    seg, err = query.find(store, tokens[1])
    if err is not None:
        return err
    hour, err = parse_bounded(tokens[2], 0, 23)
    if err is not None:
        return err
    value = forecast(seg, hour)
    return "PRED %d %d %d %s" % (seg.sid, hour, value, level_for(value))


def cmd_rank(store, tokens):
    k, err = parse_bounded(tokens[1], 1, 256)
    if err is not None:
        return err
    rows = []
    for seg in store.all_segments():
        value, hour = peak_risk(seg)
        rows.append((value, seg.sid, hour))
    ordered = order_rows(rows)
    lines = []
    for index in range(len(ordered)):
        if index >= k:
            break
        value, sid, hour = ordered[index]
        lines.append("RANK %d %d %d %d" % (index + 1, sid, hour, value))
    lines.append("TOTAL %d" % len(lines))
    return "\n".join(lines)
