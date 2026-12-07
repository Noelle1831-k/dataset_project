"""Deterministic multi-key ranking of the fleet."""

import analytics
import parser


def ranked_ships(fleet):
    ships = list(fleet["ships"])
    ships.sort(key=lambda ship: (-analytics.ship_score(ship), ship["id"]))
    return ships


def op_rank(fleet, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    limit = parser.parse_range(args[0], 1, 20)
    if limit is None:
        return "ERR ARG"
    ships = ranked_ships(fleet)
    shown = min(limit, len(ships))
    lines = []
    i = 0
    while i < shown:
        ship = ships[i]
        lines.append("RANK %d %s %d" % (i + 1, ship["id"], analytics.ship_score(ship)))
        i += 1
    lines.append("RANKED %d total=%d" % (shown, len(ships)))
    return "\n".join(lines)
