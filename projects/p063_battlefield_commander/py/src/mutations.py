"""Recruitment, movement and deterministic combat state transitions."""

from parser import parse_id, parse_int, parse_kind, parse_sector, fail
from store import (find_unit, new_state, sector_units, army_power,
                   terrain_factor, unit_power)
from history import push_snapshot


def init_game(state, args):
    if len(args) != 3:
        return fail("E_ARGS")
    gold = parse_int(args[0], 0, 1000000)
    supply = parse_int(args[1], 0, 1000000)
    morale = parse_int(args[2], 0, 100)
    if gold is None or supply is None or morale is None:
        return fail("E_ARGS")
    fresh = new_state()
    fresh["initialized"] = True
    fresh["gold"] = gold
    fresh["supply"] = supply
    fresh["morale"] = morale
    state.clear()
    state.update(fresh)
    return "OK INIT " + str(gold) + " " + str(supply) + " " + str(morale)


def recruit(state, args):
    if not state["initialized"]:
        return fail("E_STATE")
    if len(args) != 6:
        return fail("E_ARGS")
    unit_id = parse_id(args[0])
    kind = parse_kind(args[1])
    attack = parse_int(args[2], 1, 100)
    defense = parse_int(args[3], 1, 100)
    troops = parse_int(args[4], 1, 10000)
    sector = parse_sector(args[5])
    if None in (unit_id, kind, attack, defense, troops, sector):
        return fail("E_ARGS")
    if find_unit(state, unit_id) is not None:
        return fail("E_DUP")
    gold_cost = 50 + attack * 4 + defense * 3 + troops // 10
    supply_cost = 20 + troops // 20
    if state["gold"] < gold_cost:
        return fail("E_GOLD")
    if state["supply"] < supply_cost:
        return fail("E_SUPPLY")
    push_snapshot(state)
    state["gold"] -= gold_cost
    state["supply"] -= supply_cost
    state["turn"] += 1
    state["units"][unit_id] = {
        "id": unit_id, "kind": kind, "attack": attack, "defense": defense,
        "troops": troops, "sector": sector, "active": True,
    }
    return "OK RECRUIT " + unit_id + " " + str(gold_cost) + " " + str(supply_cost) + \
        " " + str(state["gold"]) + " " + str(state["supply"])


def move_unit(state, args):
    if not state["initialized"]:
        return fail("E_STATE")
    if len(args) != 2:
        return fail("E_ARGS")
    unit_id = parse_id(args[0])
    sector = parse_sector(args[1])
    if unit_id is None or sector is None:
        return fail("E_ARGS")
    unit = find_unit(state, unit_id)
    if unit is None:
        return fail("E_NOID")
    if not unit["active"] or unit["troops"] <= 0:
        return fail("E_INACTIVE")
    old = unit["sector"]
    distance = abs(sector - old)
    if distance == 0:
        return "OK MOVE " + unit_id + " " + str(sector) + " 0"
    cost = distance * (1 + unit["troops"] // 500)
    if state["supply"] < cost:
        return fail("E_SUPPLY")
    push_snapshot(state)
    state["supply"] -= cost
    state["turn"] += 1
    unit["sector"] = sector
    return "OK MOVE " + unit_id + " " + str(sector) + " " + str(cost) + \
        " " + str(state["supply"])


def distribute_losses(state, sector, loss_total):
    units = sorted(sector_units(state, sector), key=lambda item: item["id"])
    total = sum(item["troops"] for item in units)
    losses = []
    allocated = 0
    for unit in units:
        share = loss_total * unit["troops"] // total
        losses.append(share)
        allocated += share
    remainder = loss_total - allocated
    index = 0
    while remainder > 0:
        pos = index % len(units)
        if losses[pos] < units[pos]["troops"]:
            losses[pos] += 1
            remainder -= 1
        index += 1
    for pos in range(len(units)):
        unit = units[pos]
        unit["troops"] -= losses[pos]
        if unit["troops"] <= 0:
            unit["troops"] = 0
            unit["active"] = False
    return sum(losses)


def engage(state, args):
    if not state["initialized"]:
        return fail("E_STATE")
    if len(args) != 2:
        return fail("E_ARGS")
    sector = parse_sector(args[0])
    enemy = parse_int(args[1], 1, 1000000000)
    if sector is None or enemy is None:
        return fail("E_ARGS")
    units = sector_units(state, sector)
    if not units:
        return fail("E_NOARMY")
    power = army_power(state, sector)
    sector_troops = sum(unit["troops"] for unit in units)
    push_snapshot(state)
    state["battles"] += 1
    if power >= enemy:
        loss_total = enemy * 100 // (power + 100)
        if loss_total > sector_troops:
            loss_total = sector_troops
        actual = distribute_losses(state, sector, loss_total)
        reward_gold = enemy // 3 + 10
        reward_supply = enemy // 5 + 5
        state["gold"] += reward_gold
        state["supply"] += reward_supply
        state["morale"] += 6
        if state["morale"] > 100:
            state["morale"] = 100
        state["wins"] += 1
        state["turn"] += 1
        return "RESULT VICTORY " + str(sector) + " " + str(power) + " " + \
            str(enemy) + " " + str(actual) + " " + str(state["gold"]) + " " + \
            str(state["supply"]) + " " + str(state["morale"])
    gap = enemy - power
    loss_total = sector_troops * (gap + enemy) // (enemy * 4 + 1)
    if loss_total > sector_troops:
        loss_total = sector_troops
    actual = distribute_losses(state, sector, loss_total)
    state["morale"] -= 8
    if state["morale"] < 0:
        state["morale"] = 0
    state["losses"] += 1
    state["turn"] += 1
    return "RESULT DEFEAT " + str(sector) + " " + str(power) + " " + \
        str(enemy) + " " + str(actual) + " " + str(state["gold"]) + " " + \
        str(state["supply"]) + " " + str(state["morale"])
