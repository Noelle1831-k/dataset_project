"""Filtered listings and inclusive port-range scans over the registry."""

import parser
import store


def sort_key(item):
    return (item["port"], item["id"])


def ordered(registry):
    items = list(store.all_ports(registry))
    items.sort(key=sort_key)
    return items


def matches(item, action):
    if action == "ALL":
        return True
    return item["action"] == action


def format_record(item):
    return (
        f"{item['id']} {item['port']} {item['proto']} {item['action']} "
        f"{item['score']} {item['hits']} {item['denied']}"
    )


def list_ports(registry, args):
    if len(args) > 1:
        return ["ERR ARG"]
    action = "ALL"
    if len(args) == 1:
        action = args[0]
    if action != "ALL" and not parser.valid_action(action):
        return ["ERR ACTION"]
    rows = []
    for item in ordered(registry):
        if matches(item, action):
            rows.append(format_record(item))
    return [f"LIST {len(rows)}"] + rows


def range_scan(registry, args):
    if len(args) < 2 or len(args) > 3:
        return ["ERR ARG"]
    low = parser.parse_int(args[0])
    high = parser.parse_int(args[1])
    if low is None or high is None:
        return ["ERR INT"]
    if low < parser.PORT_MIN or high > parser.PORT_MAX or low > high:
        return ["ERR RANGE"]
    action = "ALL"
    if len(args) == 3:
        action = args[2]
        if not parser.valid_action(action):
            return ["ERR ACTION"]
    rows = []
    for item in ordered(registry):
        if item["port"] < low or item["port"] > high:
            continue
        if matches(item, action):
            rows.append(format_record(item))
    return [f"SCAN {len(rows)}"] + rows
