import analytics
import history
from parser import error, ok
from store import adjacent, valid_tid

RECRUIT_COST = 5
DEVELOP_BASE = 40
MAX_LEVEL = 3
ATTACK_POWER = 3
DEFENCE_POWER = 2
FORTIFICATION = 10
NEUTRAL_GROWTH = 2


def recruit(game, tid, units):
    if not valid_tid(game, tid):
        return error("BAD_TERRITORY")
    if units <= 0 or units > 100000:
        return error("BAD_UNITS")
    territory = game["terr"][tid - 1]
    if territory["owner"] != 1:
        return error("NOT_OWNED")
    cost = units * RECRUIT_COST
    if cost > game["gold"]:
        return error("INSUFFICIENT_GOLD")
    history.record(game, "RECRUIT")
    game["gold"] -= cost
    territory["garrison"] += units
    return ok("RECRUIT", tid, units, "gold=" + str(game["gold"]))


def develop(game, tid):
    if not valid_tid(game, tid):
        return error("BAD_TERRITORY")
    territory = game["terr"][tid - 1]
    if territory["owner"] != 1:
        return error("NOT_OWNED")
    if territory["level"] >= MAX_LEVEL:
        return error("MAX_LEVEL")
    cost = (territory["level"] + 1) * DEVELOP_BASE
    if cost > game["gold"]:
        return error("INSUFFICIENT_GOLD")
    history.record(game, "DEVELOP")
    game["gold"] -= cost
    territory["level"] += 1
    territory["value"] += 10
    return ok("DEVELOP", tid, "level=" + str(territory["level"]), "gold=" + str(game["gold"]))


def move(game, src, dst, units):
    if not valid_tid(game, src) or not valid_tid(game, dst):
        return error("BAD_TERRITORY")
    if units <= 0 or units > 100000:
        return error("BAD_UNITS")
    source = game["terr"][src - 1]
    target = game["terr"][dst - 1]
    if source["owner"] != 1 or target["owner"] != 1:
        return error("NOT_OWNED")
    if not adjacent(game, src, dst):
        return error("NOT_ADJACENT")
    if source["garrison"] < units:
        return error("INSUFFICIENT_UNITS")
    history.record(game, "MOVE")
    source["garrison"] -= units
    target["garrison"] += units
    return ok("MOVE", src, dst, units)


def attack(game, src, dst, units):
    if not valid_tid(game, src) or not valid_tid(game, dst):
        return error("BAD_TERRITORY")
    if units <= 0 or units > 100000:
        return error("BAD_UNITS")
    source = game["terr"][src - 1]
    target = game["terr"][dst - 1]
    if source["owner"] != 1:
        return error("NOT_OWNED")
    if not adjacent(game, src, dst):
        return error("NOT_ADJACENT")
    if target["owner"] == 1:
        return error("ALREADY_OWNED")
    if source["garrison"] < units:
        return error("INSUFFICIENT_UNITS")
    history.record(game, "ATTACK")
    source["garrison"] -= units
    defence = target["garrison"] * DEFENCE_POWER + FORTIFICATION
    if units * ATTACK_POWER >= defence:
        survivors = units - (defence + ATTACK_POWER - 1) // ATTACK_POWER
        if survivors < 0:
            survivors = 0
        target["owner"] = 1
        target["garrison"] = survivors
        return ok("ATTACK", dst, "CAPTURED", "garrison=" + str(survivors), "gold=" + str(game["gold"]))
    dealt = (units * ATTACK_POWER) // DEFENCE_POWER
    remaining = target["garrison"] - dealt
    if remaining < 0:
        remaining = 0
    target["garrison"] = remaining
    return ok("ATTACK", dst, "REPELLED", "lost=" + str(units), "enemy=" + str(remaining))


def step(game):
    income = analytics.income_of(game)
    history.record(game, "STEP")
    game["gold"] += income
    for territory in game["terr"]:
        if territory["owner"] == 0:
            territory["garrison"] += NEUTRAL_GROWTH
    game["turn"] += 1
    return ok("STEP", "turn=" + str(game["turn"]), "gold=" + str(game["gold"]), "income=" + str(income))
