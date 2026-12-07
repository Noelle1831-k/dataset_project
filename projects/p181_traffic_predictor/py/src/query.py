"""Predicate filtering, listing and deterministic length/id ordering."""

from parser import parse_int, parse_class, MAX_ID, parse_bounded


def find(store, token):
    sid = parse_int(token)
    if sid is None:
        return None, "ERR TYPE"
    seg = store.get(sid)
    if seg is None:
        return None, "ERR NOTFOUND"
    return seg, None


def matches(seg, cls, min_len, max_len):
    if cls is not None and seg.cls != cls:
        return False
    if seg.length_m < min_len:
        return False
    if seg.length_m > max_len:
        return False
    return True


def sort_by_length(segs):
    arr = list(segs)
    i = 1
    while i < len(arr):
        cur = arr[i]
        j = i - 1
        while j >= 0:
            left = arr[j]
            if left.length_m < cur.length_m:
                break
            if left.length_m == cur.length_m and left.sid < cur.sid:
                break
            arr[j + 1] = left
            j -= 1
        arr[j + 1] = cur
        i += 1
    return arr


def observed_hours(seg):
    rows = []
    hour = 0
    while hour < 24:
        slot = seg.slot(hour)
        if slot is not None:
            rows.append((hour, slot))
        hour += 1
    return rows


def format_seg(seg):
    return "SEG %d %s %s %d %d" % (seg.sid, seg.name, seg.cls, seg.lanes, seg.length_m)


def cmd_query(store, tokens):
    token = tokens[1]
    if token == "*":
        cls = None
    else:
        cls = parse_class(token)
        if cls is None:
            return "ERR TYPE"
    min_len, err = parse_bounded(tokens[2], 0, MAX_ID)
    if err is not None:
        return err
    max_len, err = parse_bounded(tokens[3], 0, MAX_ID)
    if err is not None:
        return err
    if min_len > max_len:
        return "ERR RANGE"
    hits = []
    for seg in store.all_segments():
        if matches(seg, cls, min_len, max_len):
            hits.append(seg)
    ordered = sort_by_length(hits)
    lines = [format_seg(seg) for seg in ordered]
    lines.append("TOTAL %d" % len(ordered))
    return "\n".join(lines)
