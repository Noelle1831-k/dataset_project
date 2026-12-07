"""Filtering, listing and predicate scans over territories and empires."""

from parser import parse_int, terrain_name, valid_empire_name
from store import NEUTRAL


def owner_label(game, owner):
    if owner == NEUTRAL or owner < 0 or owner >= len(game.empires):
        return "neutral"
    return game.empires[owner].name


def census(game):
    owned = 0
    neutral = 0
    water = 0
    for terr in game.territories:
        if terr.terrain == 4:
            water += 1
        elif terr.owner == NEUTRAL:
            neutral += 1
        else:
            owned += 1
    return owned, neutral, water


def query_empire(game, name):
    if not valid_empire_name(name):
        return ["ERR ARG"]
    idx = game.find_empire(name)
    if idx < 0:
        return ["ERR EMPIRE"]
    emp = game.empires[idx]
    count = game.owned_count(idx)
    troops = game.owned_troops(idx)
    lines = ["EMPIRE %s gold=%d terr=%d troops=%d" % (emp.name, emp.gold, count, troops)]
    for terr in game.territories:
        if terr.owner != idx:
            continue
        lines.append("T %d %s %d %d"
                     % (terr.tid, terrain_name(terr.terrain), terr.troops, terr.income))
    return lines


def query_terr(game, tid_text):
    tid = parse_int(tid_text)
    if tid is None:
        return ["ERR ARG"]
    if tid < 1 or tid > game.count:
        return ["ERR TERR"]
    terr = game.territories[tid - 1]
    lines = ["TERR %d %s %s %d %d %d adj=%d"
             % (terr.tid, terrain_name(terr.terrain), owner_label(game, terr.owner),
                terr.troops, terr.income, terr.defense, len(terr.neighbors))]
    return lines


def query_map(game):
    owned, neutral, water = census(game)
    lines = ["MAP terr=%d owned=%d neutral=%d water=%d"
             % (game.count, owned, neutral, water)]
    for terr in game.territories:
        lines.append("T %d %s %s %d"
                     % (terr.tid, terrain_name(terr.terrain),
                        owner_label(game, terr.owner), terr.troops))
    return lines


def query(game, args):
    if len(args) < 1:
        return ["ERR SYNTAX"]
    if not game.ready:
        return ["ERR INIT"]
    sub = args[0].upper()
    if sub == "EMPIRE":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        return query_empire(game, args[1])
    if sub == "TERR":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        return query_terr(game, args[1])
    if sub == "MAP":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        return query_map(game)
    return ["ERR ARG"]
