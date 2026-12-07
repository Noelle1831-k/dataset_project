"""State transitions: INIT, VISIT, SCAN and REPAIR."""

import history
import parser
import store


def _range(text, low, high):
    return parser.parse_range(text, low, high)


def op_init(fleet, log, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    fuel = _range(args[1], 0, 9999)
    hull = _range(args[2], 1, store.HULL_CAP)
    if fuel is None or hull is None:
        return "ERR ARG"
    if store.find_ship(fleet, ship_id) is not None:
        return "ERR DUP_ID"
    if len(fleet["ships"]) >= store.MAX_SHIPS:
        return "ERR FULL"
    history.push(log, fleet)
    store.add_ship(fleet, ship_id, fuel, hull)
    return "INIT %s pos=SOL fuel=%d hull=%d" % (ship_id, fuel, hull)


def op_visit(fleet, log, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    ship = store.find_ship(fleet, ship_id)
    if ship is None:
        return "ERR NO_SHIP"
    if ship["status"] != "ok":
        return "ERR LOST"
    body_idx = store.find_body(args[1])
    if body_idx < 0:
        return "ERR NO_BODY"
    if body_idx == ship["pos"]:
        return "ERR SAME"
    cost = store.travel_cost(ship["pos"], body_idx)
    if ship["fuel"] < cost:
        return "ERR FUEL"
    history.push(log, fleet)
    ship["fuel"] -= cost
    ship["pos"] = body_idx
    ship["visited"][body_idx] = 1
    hazard = store.BODIES[body_idx]["hazard"]
    while hazard > 0:
        ship["hull"] -= 1
        hazard -= 1
        if ship["hull"] <= 0:
            ship["hull"] = 0
            ship["status"] = "lost"
            break
    return "VISIT %s %s cost=%d fuel=%d hull=%d status=%s" % (
        ship_id, store.BODIES[body_idx]["code"], cost,
        ship["fuel"], ship["hull"], ship["status"])


def op_scan(fleet, log, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    ship = store.find_ship(fleet, ship_id)
    if ship is None:
        return "ERR NO_SHIP"
    if ship["status"] != "ok":
        return "ERR LOST"
    body_idx = ship["pos"]
    if body_idx == 0:
        return "ERR NO_DATA"
    if ship["scanned"][body_idx] != 0:
        return "ERR DUP_SCAN"
    gain = store.BODIES[body_idx]["sci"]
    if gain <= 0:
        return "ERR NO_DATA"
    history.push(log, fleet)
    ship["science"] += gain
    ship["scans"] += 1
    ship["scanned"][body_idx] = 1
    return "SCAN %s %s gain=%d science=%d scans=%d" % (
        ship_id, store.BODIES[body_idx]["code"], gain,
        ship["science"], ship["scans"])


def op_repair(fleet, log, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    units = _range(args[1], 1, 50)
    if units is None:
        return "ERR ARG"
    ship = store.find_ship(fleet, ship_id)
    if ship is None:
        return "ERR NO_SHIP"
    if ship["status"] != "ok":
        return "ERR LOST"
    space = store.HULL_CAP - ship["hull"]
    budget = ship["fuel"] // 3
    repaired = units
    if repaired > space:
        repaired = space
    if repaired > budget:
        repaired = budget
    if repaired <= 0:
        return "ERR NO_RESOURCE"
    history.push(log, fleet)
    ship["hull"] += repaired
    ship["fuel"] -= repaired * 3
    return "REPAIR %s units=%d hull=%d fuel=%d" % (
        ship_id, repaired, ship["hull"], ship["fuel"])
