"""QUERY handlers: filtering, range scans and listing."""

import parser
import ranking
import store


def _query_ships(game, tokens):
    if len(tokens) == 2:
        chosen = ranking.rank_ships(game, list(game.ships.values()))
    elif len(tokens) == 4:
        mode = parser.upper(tokens[2])
        if mode == "CLASS":
            cls = parser.class_index(tokens[3])
            if cls < 0:
                return ["ERR CLASS"]
            chosen = ranking.rank_ships(
                game, [s for s in game.ships.values() if s["cls"] == cls]
            )
        elif mode == "TOP":
            limit = parser.parse_int(tokens[3], 1, 100)
            if limit is None:
                return ["ERR LIMIT"]
            chosen = ranking.top_ships(game, list(game.ships.values()), limit)
        else:
            return ["ERR SYNTAX"]
    else:
        return ["ERR SYNTAX"]
    lines = []
    for ship in chosen:
        row = store.ship_class(ship["cls"])
        lines.append(
            "SHIP %d %s %d %d" % (ship["id"], row[0], ship["hull"], store.power(game, ship))
        )
    lines.append("TOTAL %d" % len(chosen))
    return lines


def _query_colonies(game, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    chosen = ranking.rank_colonies(game, list(game.colonies.values()))
    lines = []
    for colony in chosen:
        row = store.planet(colony["pid"])
        lines.append(
            "COLONY %d %s %d %d"
            % (colony["pid"], row[1], colony["pop"], ranking.colony_income(game, colony))
        )
    lines.append("TOTAL %d" % len(chosen))
    return lines


def _query_planets(game, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    lines = []
    for row in store.PLANETS:
        status = "COLONY" if row[0] in game.colonies else "FREE"
        lines.append(
            "PLANET %d %s %d %d %d %s" % (row[0], row[1], row[2], row[3], row[4], status)
        )
    lines.append("TOTAL %d" % len(store.PLANETS))
    return lines


def _query_techs(game, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rows = ranking.tech_rows(game)
    lines = []
    for tid, name, level, bonus in rows:
        lines.append("TECH %d %s %d %d" % (tid, name, level, bonus))
    lines.append("TOTAL %d" % len(rows))
    return lines


def cmd_query(game, tokens):
    if not game.ready:
        return ["ERR STATE"]
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    kind = parser.upper(tokens[1])
    if kind == "SHIPS":
        return _query_ships(game, tokens)
    if kind == "COLONIES":
        return _query_colonies(game, tokens)
    if kind == "PLANETS":
        return _query_planets(game, tokens)
    if kind == "TECHS":
        return _query_techs(game, tokens)
    return ["ERR QUERY"]
