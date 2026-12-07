"""Predicate filtering and sector range scans over the fleet index."""

import parser


def matches_sector(ship, sector):
    """A negative sector selector matches every sector."""
    if sector < 0:
        return True
    return ship.sector == sector


def select_ships(state, sector):
    ships = []
    for sid in state.ordered_ids():
        ship = state.find(sid)
        if ship is None:
            continue
        if not matches_sector(ship, sector):
            continue
        ships.append(ship)
    return ships


def sector_label(sector):
    if sector < 0:
        return "*"
    return str(sector)


def format_ship(ship):
    return "SHIP %s %s power=%d hull=%d" % (ship.sid, ship.cls, ship.power, ship.hull)


def cmd_query(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    sector = parser.parse_sector(args[0])
    if sector is None:
        return ["ERR RANGE"]
    ships = select_ships(state, sector)
    lines = ["OK QUERY %s n=%d" % (sector_label(sector), len(ships))]
    for ship in ships:
        lines.append(format_ship(ship))
    return lines
