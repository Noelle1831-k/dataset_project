"""Filtered listings and ranked result rendering."""

import parser
import ranking
import store as store_mod


def item_row(item):
    return " ".join([
        item["id"], str(item["layer"]), str(item["x"]), str(item["y"]),
        str(item["w"]), str(item["h"]), item["color"], item["brush"],
        str(item["size"]), str(item["opacity"]), item["blend"],
    ])


def query_list(store, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    layer, err = parser.parse_filter_layer(args[0])
    if err:
        return [err]
    blend, err = parser.parse_filter_blend(args[1])
    if err:
        return [err]
    low, err = parser.int_in(args[2], 0, 100)
    if err:
        return [err]
    high, err = parser.int_in(args[3], 0, 100)
    if err:
        return [err]
    if low > high:
        return ["ERR RANGE"]
    rows = []
    for item in store_mod.all_items(store):
        if layer >= 0 and item["layer"] != layer:
            continue
        if blend != "ALL" and item["blend"] != blend:
            continue
        if item["opacity"] < low or item["opacity"] > high:
            continue
        rows.append(item_row(item))
    return [str(len(rows))] + rows


def query_top(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    metric = args[0]
    if metric not in ("area", "weight", "opacity", "size"):
        return ["ERR VALUE"]
    k, err = parser.int_in(args[1], 1, 100)
    if err:
        return [err]
    layer, err = parser.parse_filter_layer(args[2])
    if err:
        return [err]
    values = ranking.top_items(store, metric, k, layer)
    rows = [str(len(values))]
    for index, pair in enumerate(values, 1):
        rows.append(str(index) + " " + pair[1] + " " + str(pair[0]))
    return rows


def handle_query(store, args):
    if not args:
        return ["ERR SYNTAX"]
    if args[0] == "LIST":
        return query_list(store, args[1:])
    if args[0] == "TOP":
        return query_top(store, args[1:])
    return ["ERR SYNTAX"]
