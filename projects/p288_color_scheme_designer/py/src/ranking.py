"""Integer harmony scoring and deterministic top-K ranking."""

from parser import parse_int, in_range

ERR_RANGE = "ERR RANGE"
HUE_ANCHOR = 210


def color_distance(hue):
    delta = hue - HUE_ANCHOR
    if delta < 0:
        delta = -delta
    if delta > 180:
        delta = 360 - delta
    return delta


def score_of(item):
    hue_part = (180 - color_distance(item["hue"])) * 20
    sat_part = 1000 - abs(item["sat"] - 650)
    bri_part = 1000 - abs(item["bri"] - 550)
    total = hue_part + sat_part + bri_part
    if total < 0:
        return 0
    return total


def compare_items(left, right):
    if left[1] > right[1]:
        return -1
    if left[1] < right[1]:
        return 1
    if left[0] < right[0]:
        return -1
    if left[0] > right[0]:
        return 1
    return 0


def rank_items(store, limit):
    pool = []
    for item_id in store.sorted_ids():
        item = store.get(item_id)
        pool.append((item_id, score_of(item), item["name"]))
    pool.sort(key=lambda row: (-row[1], row[0]))
    trimmed = pool[:limit]
    lines = ["RESULT %d" % len(trimmed)]
    position = 0
    while position < len(trimmed):
        row = trimmed[position]
        lines.append("RANK %d %s %d %s" % (position + 1, row[0], row[1], row[2]))
        position += 1
    return lines


def validate_limit(token):
    value = parse_int(token)
    if not in_range(value, 1, 100):
        return None
    return value
