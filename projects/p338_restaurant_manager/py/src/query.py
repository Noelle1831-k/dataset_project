"""Filters and scans shared by ranking, analytics and reports."""

import store


def ranked_entries(state):
    entries = []
    for dish in state["dishes"]:
        if dish["plates"] <= 0:
            continue
        net = dish["revenue"] - dish["cost"]
        entries.append({"name": dish["name"], "net": net, "plates": dish["plates"]})
    return entries


def price_list(state):
    prices = []
    for dish in state["dishes"]:
        prices.append(dish["price"])
    return sorted(prices)


def best_by_net(state):
    best = None
    for dish in state["dishes"]:
        if dish["plates"] <= 0:
            continue
        net = dish["revenue"] - dish["cost"]
        if best is None or net > best[1]:
            best = (dish["name"], net)
        elif net == best[1] and dish["name"] < best[0]:
            best = (dish["name"], net)
    return best


def count_active_staff(state):
    active = 0
    for member in state["staff"]:
        if member["skill"] > 0:
            active += 1
    return active


def menu_size(state):
    return len(state["dishes"])
