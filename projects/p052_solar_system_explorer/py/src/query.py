"""Catalog filtering and listing queries."""

import parser
import store

FILTERS = ("all", "scanned", "unscanned", "hazard", "reachable")


def body_order():
    order = list(range(store.body_count()))
    order.sort(key=lambda idx: (store.BODIES[idx]["dist"], store.BODIES[idx]["code"]))
    return order


def matches(mode, body_idx, ship):
    body = store.BODIES[body_idx]
    if mode == "scanned":
        return ship["scanned"][body_idx] == 1
    if mode == "unscanned":
        if body_idx == 0:
            return False
        return ship["scanned"][body_idx] == 0
    if mode == "hazard":
        return body["hazard"] > 0
    if mode == "reachable":
        return store.travel_cost(ship["pos"], body_idx) <= ship["fuel"]
    return True


def body_line(body_idx, ship):
    body = store.BODIES[body_idx]
    cost = store.travel_cost(ship["pos"], body_idx)
    return "BODY %s kind=%s dist=%d sci=%d parent=%s visited=%d scanned=%d cost=%d" % (
        body["code"], body["kind"], body["dist"], body["sci"], body["parent"],
        ship["visited"][body_idx], ship["scanned"][body_idx], cost)


def op_catalog(fleet, args):
    if len(args) < 1 or len(args) > 2:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    ship = store.find_ship(fleet, ship_id)
    if ship is None:
        return "ERR NO_SHIP"
    mode = "all"
    if len(args) == 2:
        mode = args[1]
        if mode not in FILTERS:
            return "ERR ARG"
    lines = []
    count = 0
    for body_idx in body_order():
        if matches(mode, body_idx, ship):
            count += 1
            lines.append(body_line(body_idx, ship))
    header = "CATALOG %s %s count=%d" % (ship_id, mode, count)
    if not lines:
        return header
    return header + "\n" + "\n".join(lines)
