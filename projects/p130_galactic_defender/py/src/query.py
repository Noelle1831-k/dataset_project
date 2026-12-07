"""Read-only query dispatch and output formatting."""

from analytics import compute_stats
from parser import parse_bounded, parse_int
from ranking import rank_ships
from store import find_ship, planet_value, ship_ids_at


def query_ship(state, args):
    if len(args) != 1:
        return "ERR BAD_ARG"
    ship_id = parse_bounded(args[0], 1, 999999)
    if ship_id is None:
        return "ERR BAD_ARG"
    ship = find_ship(state, ship_id)
    if ship is None:
        return "ERR UNKNOWN_SHIP"
    return "SHIP %d %d %d %d %d %d %d" % (
        ship.id, ship.planet, ship.attack, ship.hull,
        ship.fuel, ship.kills, ship.alive,
    )


def query_planet(state, args):
    if len(args) != 1:
        return "ERR BAD_ARG"
    planet = parse_int(args[0])
    if planet is None:
        return "ERR BAD_ARG"
    if planet < 1 or planet > state.planet_count:
        return "ERR PLANET"
    value = planet_value(planet, state.planet_count)
    ids = ship_ids_at(state, planet)
    parts = ["PLANET", str(planet), str(value), str(len(ids))]
    for ship_id in ids:
        parts.append(str(ship_id))
    return " ".join(parts)


def query_top(state, args):
    if len(args) != 1:
        return "ERR BAD_ARG"
    count = parse_int(args[0])
    if count is None or count < 0 or count > 512:
        return "ERR BAD_ARG"
    entries = rank_ships(state)
    limit = count
    if limit > len(entries):
        limit = len(entries)
    lines = ["RANK %d" % limit]
    index = 0
    while index < limit:
        item = entries[index]
        score = item["kills"] * 1000 + item["attack"] * 10 + item["hull"]
        lines.append("RANK %d %d %d %d %d %d %d" % (
            index + 1, item["id"], score, item["kills"],
            item["attack"], item["hull"], item["planet"],
        ))
        index += 1
    return "\n".join(lines)


def query_stats(state, args):
    if len(args) != 0:
        return "ERR BAD_ARG"
    stats = compute_stats(state)
    return "STATS %d %d %d %d %d %d %d %d %d %d" % (
        stats["ships"], stats["alive"], stats["total_attack"],
        stats["total_hull"], stats["total_fuel"], stats["kills"],
        stats["mean_attack"], stats["median_attack"],
        stats["best_planet"], stats["best_score"],
    )


def handle_query(state, args):
    if len(args) < 1:
        return "ERR BAD_ARG"
    kind = args[0].upper()
    rest = args[1:]
    if kind == "SHIP":
        return query_ship(state, rest)
    if kind == "PLANET":
        return query_planet(state, rest)
    if kind == "TOP":
        return query_top(state, rest)
    if kind == "STATS":
        return query_stats(state, rest)
    return "ERR BAD_SYNTAX"
