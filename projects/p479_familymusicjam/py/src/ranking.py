"""Deterministic multi-key ordering, top-K selection and lane packing."""

from store import track_score


def sort_value(tr, key):
    if key == "score":
        return track_score(tr)
    if key == "id":
        return 0
    return tr[key]


def order(rows, key, descending):
    if key == "id":
        if descending:
            return sorted(rows, key=lambda tr: tr["id"], reverse=True)
        return sorted(rows, key=lambda tr: tr["id"])
    sign = -1 if descending else 1
    return sorted(rows, key=lambda tr: (sign * sort_value(tr, key), tr["id"]), reverse=False)


def top_k(rows, key, k, descending):
    ordered = order(rows, key, descending)
    if k < 0 or k >= len(ordered):
        return ordered
    return ordered[:k]


def pack_lanes(rows):
    ordered = sorted(rows, key=lambda tr: (tr["start"], tr["id"]))
    lanes = []
    for tr in ordered:
        start = tr["start"]
        end = start + tr["duration"]
        placed = False
        idx = 0
        while idx < len(lanes):
            if lanes[idx]["end"] <= start:
                lanes[idx]["end"] = end
                lanes[idx]["rows"].append(tr)
                placed = True
                break
            idx += 1
        if not placed:
            lanes.append({"end": end, "rows": [tr]})
    span = 0
    for lane in lanes:
        if lane["end"] > span:
            span = lane["end"]
    return lanes, span
