"""Filtering, lane/range scans and formatted alien listings."""

from parser import parse_int, valid_id
from ranking import order_by_id, rank_top


def alien_line(alien):
    return "ALIEN %s %d %d %d %d %d" % (alien.ident, alien.lane, alien.distance,
                                        alien.hp, alien.threat, alien.speed)


def emit(aliens):
    lines = [alien_line(alien) for alien in aliens]
    lines.append("END %d" % len(aliens))
    return "\n".join(lines)


def query(game, tokens):
    if len(tokens) < 2:
        return "ERR ARG"
    mode = tokens[1].upper()
    active = game.aliens
    if mode == "ALL":
        if len(tokens) != 2:
            return "ERR ARG"
        return emit(order_by_id(active))
    if mode == "TOP":
        if len(tokens) != 3:
            return "ERR ARG"
        limit = parse_int(tokens[2], 1, 50)
        if limit is None:
            return "ERR ARG"
        return emit(rank_top(active, limit))
    if mode == "LANE":
        if len(tokens) != 3:
            return "ERR ARG"
        lane = parse_int(tokens[2], 0, 7)
        if lane is None:
            return "ERR ARG"
        picked = [a for a in active if a.lane == lane]
        return emit(order_by_id(picked))
    if mode == "RANGE":
        if len(tokens) != 4:
            return "ERR ARG"
        low = parse_int(tokens[2], 0, 100)
        high = parse_int(tokens[3], 0, 100)
        if low is None or high is None or low > high:
            return "ERR ARG"
        picked = []
        for alien in active:
            if alien.distance >= low and alien.distance <= high:
                picked.append(alien)
        return emit(order_by_id(picked))
    if mode == "ID":
        if len(tokens) != 3:
            return "ERR ARG"
        ident = tokens[2]
        if not valid_id(ident):
            return "ERR ID"
        found = game.find(ident)
        if found is None:
            return emit([])
        return emit([found])
    return "ERR ARG"
