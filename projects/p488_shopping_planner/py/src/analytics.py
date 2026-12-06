"""Aggregate billing totals and distribution statistics per list."""

import parser
import store


def line_discount(item):
    if item["qty"] < 5:
        return 0
    return (item["qty"] * item["price"] * 5) // 100


def handle_total(tokens):
    if len(tokens) != 2:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    if store.find_list(list_id) is None:
        print("ERR NO_LIST")
        return
    lines = 0
    qty_sum = 0
    subtotal = 0
    discount = 0
    for entry in store.items:
        if entry["list_id"] != list_id or entry["done"] != 0:
            continue
        lines += 1
        qty_sum += entry["qty"]
        subtotal += entry["qty"] * entry["price"]
        discount += line_discount(entry)
    payable = subtotal - discount
    print("TOTAL %d %d %d %d %d %d" % (list_id, lines, qty_sum, subtotal, discount, payable))


def handle_stats(tokens):
    if len(tokens) != 2:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    if store.find_list(list_id) is None:
        print("ERR NO_LIST")
        return
    entries = store.items_of_list(list_id)
    total = len(entries)
    checked = 0
    prices = []
    cats = {}
    for entry in entries:
        if entry["done"] == 1:
            checked += 1
        prices.append(entry["price"])
        cats[entry["category"]] = 1
    prices.sort()
    if total == 0:
        low = 0
        median = 0
        high = 0
        average = 0
    else:
        low = prices[0]
        high = prices[-1]
        median = prices[(total - 1) // 2]
        average = sum(prices) // total
    print(
        "STATS %d %d %d %d %d %d %d %d %d"
        % (list_id, total, checked, total - checked, len(cats), low, median, high, average)
    )
