"""State transitions for BUILD, RESEARCH, COLONY and RAID."""

import history
import parser
import store


def _finish_tick(game):
    """Advance the clock and credit colony income after a mutation."""
    game.tick += 1
    game.credits += store.income(game)
    return game.tick


def cmd_build(game, tokens):
    if not parser.arity(tokens, 3):
        return "ERR SYNTAX"
    sid = parser.parse_int(tokens[1], 1, store.MAX_SHIP_ID)
    if sid is None:
        return "ERR ARG"
    cls = parser.class_index(tokens[2])
    if cls < 0:
        return "ERR CLASS"
    if sid in game.ships:
        return "ERR DUP"
    row = store.ship_class(cls)
    if game.credits < row[1]:
        return "ERR CREDITS"
    history.push(game)
    game.credits -= row[1]
    game.ships[sid] = {
        "id": sid,
        "cls": cls,
        "hull": row[2] + store.tech_level(game, 3) * store.TECHS[2][2],
    }
    _finish_tick(game)
    return "OK BUILD id=%d class=%s credits=%d" % (sid, row[0], game.credits)


def cmd_research(game, tokens):
    if not parser.arity(tokens, 3):
        return "ERR SYNTAX"
    tid = parser.parse_int(tokens[1], 1, 3)
    tier = parser.parse_int(tokens[2], 1, 3)
    if tid is None or tier is None:
        return "ERR ARG"
    level = store.tech_level(game, tid)
    if tier != level + 1:
        return "ERR SEQ"
    row = store.TECHS[tid - 1]
    cost = row[1] * tier
    if game.credits < cost:
        return "ERR CREDITS"
    history.push(game)
    game.credits -= cost
    game.tech[tid] = tier
    if tid == 3:
        for ship in game.ships.values():
            ship["hull"] += row[2]
    _finish_tick(game)
    return "OK RESEARCH tech=%s level=%d credits=%d" % (row[0], tier, game.credits)


def cmd_colony(game, tokens):
    if not parser.arity(tokens, 4):
        return "ERR SYNTAX"
    pid = parser.parse_int(tokens[1], 1, 6)
    sid = parser.parse_int(tokens[2], 1, store.MAX_SHIP_ID)
    pop = parser.parse_int(tokens[3], 1, 500)
    if pid is None or sid is None or pop is None:
        return "ERR ARG"
    row = store.planet(pid)
    if row is None:
        return "ERR PLANET"
    if sid not in game.ships:
        return "ERR NOENT"
    if pid in game.colonies:
        return "ERR EXISTS"
    fuel_cost = row[2] + (pop + 9) // 10
    supply = 40 + pop * 5
    if game.fuel < fuel_cost:
        return "ERR FUEL"
    if game.credits < supply:
        return "ERR CREDITS"
    history.push(game)
    game.fuel -= fuel_cost
    game.credits -= supply
    game.colonies[pid] = {"pid": pid, "sid": sid, "pop": pop}
    _finish_tick(game)
    return "OK COLONY planet=%s pid=%d pop=%d credits=%d fuel=%d" % (
        row[1], pid, pop, game.credits, game.fuel
    )


def cmd_raid(game, tokens):
    if not parser.arity(tokens, 3):
        return "ERR SYNTAX"
    pid = parser.parse_int(tokens[1], 1, 6)
    sid = parser.parse_int(tokens[2], 1, store.MAX_SHIP_ID)
    if pid is None or sid is None:
        return "ERR ARG"
    row = store.planet(pid)
    if row is None:
        return "ERR PLANET"
    if sid not in game.ships:
        return "ERR NOENT"
    if pid in game.colonies:
        return "ERR EXISTS"
    fuel_cost = row[2] // 2 + 1
    if game.fuel < fuel_cost:
        return "ERR FUEL"
    history.push(game)
    game.fuel -= fuel_cost
    ship = game.ships[sid]
    attack = store.power(game, ship)
    damage = 0
    reward = 0
    if attack >= row[3]:
        result = "WIN"
        reward = row[4] * 2
        damage = row[3] // 4
        game.credits += reward
    else:
        result = "LOSE"
        damage = row[3] - attack
    ship["hull"] -= damage
    status = "ALIVE"
    if ship["hull"] <= 0:
        del game.ships[sid]
        status = "DESTROYED"
    _finish_tick(game)
    return "OK RAID planet=%s result=%s damage=%d reward=%d credits=%d ship=%s" % (
        row[1], result, damage, reward, game.credits, status
    )
