"""Deterministic multi-key ranking of the fleet."""

import parser

DEFAULT_TOP = 5
MAX_TOP = 20


def score_of(ship):
    return ship.power * 10 + ship.hull * 3 + ship.upgrades * 7


def rank_key(ship):
    return (-score_of(ship), ship.sid)


def rank_ships(state):
    """Return every ship ordered by descending score then ascending id."""
    ships = []
    for sid in state.ordered_ids():
        ships.append(state.find(sid))
    ships.sort(key=rank_key)
    return ships


def cmd_rank(state, args):
    if len(args) > 1:
        return ["ERR SYNTAX"]
    limit = DEFAULT_TOP
    if len(args) == 1:
        value = parser.parse_int(args[0])
        if value is None:
            return ["ERR ARGS"]
        if value <= 0:
            return ["ERR RANGE"]
        limit = value
    if limit > MAX_TOP:
        limit = MAX_TOP
    ships = rank_ships(state)
    if len(ships) < limit:
        limit = len(ships)
    lines = ["OK RANK n=%d" % limit]
    for index in range(limit):
        ship = ships[index]
        lines.append("R %d %s %d" % (index + 1, ship.sid, score_of(ship)))
    return lines
