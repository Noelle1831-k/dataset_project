from functools import cmp_to_key
from parser import TOP_K_MAX, classify_int
from store import all_items


def trend_of(item):
    score = item["score"] * 4
    mood = item["sent"] * 25
    reach = item["views"] * 7
    return score + mood + reach


def compare_trend(left, right):
    lt = trend_of(left)
    rt = trend_of(right)
    if lt > rt:
        return -1
    if lt < rt:
        return 1
    if left["score"] > right["score"]:
        return -1
    if left["score"] < right["score"]:
        return 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def rank_rows(store):
    rows = all_items(store)
    rows.sort(key=cmp_to_key(compare_trend))
    return rows


def top_rows(store, k):
    ordered = rank_rows(store)
    cut = k
    if cut > len(ordered):
        cut = len(ordered)
    head = []
    idx = 0
    while idx < cut:
        head.append(ordered[idx])
        idx = idx + 1
    return head


def parse_topk(tok):
    status, value = classify_int(tok, 1, TOP_K_MAX)
    if status == "bad":
        return ("bad", 0)
    if status == "range":
        return ("range", 0)
    return ("ok", value)
