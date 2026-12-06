"""Filtering scans and the greedy zone-route planner."""

import parser
import store


def unchecked_of(list_id):
    picked = []
    for entry in store.items:
        if entry["list_id"] == list_id and entry["done"] == 0:
            picked.append(entry)
    return picked


def selection_key(item, current_zone):
    return (abs(item["zone"] - current_zone), item["zone"], -item["priority"], item["id"])


def plan_route(list_id):
    """Greedy nearest-zone walk: returns (ordered items, total distance)."""
    pending = unchecked_of(list_id)
    ordered = []
    current = 0
    distance = 0
    while pending:
        best = pending[0]
        best_key = selection_key(best, current)
        for cand in pending:
            key = selection_key(cand, current)
            if key < best_key:
                best = cand
                best_key = key
        distance += abs(best["zone"] - current)
        current = best["zone"]
        ordered.append(best)
        pending.remove(best)
    distance += abs(current - 0)
    return (ordered, distance)


def handle_route(tokens):
    if len(tokens) != 2:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    if store.find_list(list_id) is None:
        print("ERR NO_LIST")
        return
    ordered, distance = plan_route(list_id)
    parts = ["ROUTE", str(list_id), str(len(ordered)), str(distance)]
    for entry in ordered:
        parts.append(str(entry["id"]))
    print(" ".join(parts))


def handle_filter(tokens):
    if len(tokens) != 3:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    if store.find_list(list_id) is None:
        print("ERR NO_LIST")
        return
    category = tokens[2]
    if category != "*" and not parser.valid_word(category, 16):
        print("ERR NAME")
        return
    hits = []
    for entry in unchecked_of(list_id):
        if category == "*" or entry["category"] == category:
            hits.append(entry["id"])
    hits.sort()
    parts = ["FILTER", str(len(hits))]
    for item_id in hits:
        parts.append(str(item_id))
    print(" ".join(parts))
