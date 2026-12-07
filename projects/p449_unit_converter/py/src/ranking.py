"""Deterministic multi-key ordering for unit listings and factor scans."""

DIM_ORDER = {"length": 0, "mass": 1, "volume": 2, "temp": 3, "time": 4}


def sort_key(rec):
    rank = DIM_ORDER.get(rec["dim"], 99)
    return (rank, rec["factor"], rec["name"])


def sort_units(records):
    arr = list(records)
    n = len(arr)
    i = 1
    while i < n:
        cur = arr[i]
        j = i - 1
        while j >= 0 and sort_key(arr[j]) > sort_key(cur):
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = cur
        i += 1
    return arr


def top_factors(records, k):
    ordered = sort_units(records)
    picked = []
    index = 0
    while index < len(ordered) and len(picked) < k:
        picked.append(ordered[index])
        index += 1
    return picked


def extremes(records):
    if len(records) == 0:
        return 0, 0
    low = records[0]["factor"]
    high = records[0]["factor"]
    for rec in records[1:]:
        if rec["factor"] < low:
            low = rec["factor"]
        elif rec["factor"] > high:
            high = rec["factor"]
    return low, high
