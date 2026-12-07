"""Scores, report rendering and global aggregate statistics."""

import parser
import store


def ship_score(ship):
    science = ship["science"]
    return science * 10 + ship["scans"] * 7 + ship["fuel"] * 2 + ship["hull"] * 3


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def op_report(fleet, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    ship_id = args[0]
    if not parser.valid_id(ship_id):
        return "ERR ARG"
    ship = store.find_ship(fleet, ship_id)
    if ship is None:
        return "ERR NO_SHIP"
    pos_code = store.BODIES[ship["pos"]]["code"]
    line = "REPORT %s pos=%s fuel=%d hull=%d science=%d scans=%d status=%s" % (
        ship_id, pos_code, ship["fuel"], ship["hull"],
        ship["science"], ship["scans"], ship["status"])
    return line + "\nSCORE %s %d" % (ship_id, ship_score(ship))


def op_stats(fleet, args):
    if args:
        return "ERR SYNTAX"
    ships = fleet["ships"]
    total = len(ships)
    scans = 0
    science = 0
    visited = 0
    lost = 0
    for ship in ships:
        scans += ship["scans"]
        science += ship["science"]
        visited += sum(ship["visited"])
        if ship["status"] == "lost":
            lost += 1
    mean = 0
    if total > 0:
        mean = science // total
    median = median_of([ship["science"] for ship in ships])
    best = "-"
    if ships:
        top = min(ships, key=lambda ship: (-ship_score(ship), ship["id"]))
        best = top["id"]
    return "STATS ships=%d scans=%d science=%d mean=%d median=%d best=%s lost=%d visited=%d" % (
        total, scans, science, mean, median, best, lost, visited)
