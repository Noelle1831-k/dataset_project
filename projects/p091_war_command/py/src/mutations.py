"""State transitions: recruit, deploy, battle resolution and disband."""

import history
import parser
import store


def init(game, gold, supply_cap):
    """Reset the whole empire and drop any pending undo history."""
    game["state"] = store.new_state(gold, supply_cap)
    game["undo"] = []
    return ["OK INIT %d %d" % (gold, supply_cap)]


def recruit(game, unit_id, type_token, count_token):
    """Create a unit, charging gold and supply before it joins HOME."""
    state = game["state"]
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    if not parser.valid_id(unit_id):
        return [parser.error("BAD_ID")]
    code = parser.known_type(type_token)
    if code is None:
        return [parser.error("BAD_TYPE")]
    count = parser.parse_nonneg(count_token)
    if count is None:
        return [parser.error("BAD_INT")]
    if count <= 0 or count > 1000:
        return [parser.error("BAD_COUNT")]
    if store.find_unit(state, unit_id) >= 0:
        return [parser.error("DUP_ID")]
    if len(state["units"]) >= store.UNIT_CAP:
        return [parser.error("LIMIT")]
    cost = count * store.UNIT_COST[code]
    if cost > state["gold"]:
        return [parser.error("NO_GOLD")]
    need = count * store.UNIT_SUP[code]
    if store.supply_used(state) + need > state["cap"]:
        return [parser.error("NO_SUPPLY")]
    history.push(game)
    state["gold"] -= cost
    state["units"].append({"id": unit_id, "type": code,
                           "count": count, "terr": store.HOME})
    return ["OK RECRUIT %s %s %d %d" % (unit_id, code, count, state["gold"])]


def deploy(game, unit_id, terr_name):
    """Move an existing unit onto a friendly territory."""
    state = game["state"]
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    if not parser.valid_id(unit_id):
        return [parser.error("BAD_ID")]
    index = store.find_unit(state, unit_id)
    if index < 0:
        return [parser.error("NO_UNIT")]
    terr = store.find_terr(state, terr_name)
    if terr is None:
        return [parser.error("NO_TERR")]
    if not terr["owned"]:
        return [parser.error("NO_OWN")]
    unit = state["units"][index]
    if unit["terr"] != terr_name:
        history.push(game)
        unit["terr"] = terr_name
    return ["OK DEPLOY %s %s %d" % (unit_id, terr_name, store.supply_used(state))]


def attack(game, unit_id, terr_name):
    """Resolve one deterministic battle and report losses, survivors and gold."""
    state = game["state"]
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    if not parser.valid_id(unit_id):
        return [parser.error("BAD_ID")]
    index = store.find_unit(state, unit_id)
    if index < 0:
        return [parser.error("NO_UNIT")]
    terr = store.find_terr(state, terr_name)
    if terr is None:
        return [parser.error("NO_TERR")]
    if terr["owned"]:
        return [parser.error("OWN_TERR")]
    unit = state["units"][index]
    atk = store.UNIT_ATK[unit["type"]]
    power = unit["count"] * atk
    defense = terr["defense"]
    history.push(game)
    if power > defense:
        losses = (defense + atk - 1) // atk
        if losses > unit["count"]:
            losses = unit["count"]
        remaining = unit["count"] - losses
        gain = defense // 2
        terr["owned"] = True
        terr["defense"] = 0
        state["gold"] += gain
        verdict = "WIN"
        if remaining > 0:
            unit["count"] = remaining
        else:
            store.remove_unit(state, index)
    else:
        losses = (defense - power) // atk + 1
        if losses > unit["count"]:
            losses = unit["count"]
        remaining = unit["count"] - losses
        terr["defense"] = defense - power // 2
        verdict = "LOSE"
        if remaining > 0:
            unit["count"] = remaining
        else:
            store.remove_unit(state, index)
    return ["OK ATTACK %s %s %s %d %d %d"
            % (unit_id, terr_name, verdict, losses, remaining, state["gold"])]


def disband(game, unit_id):
    """Delete a unit and refund one quarter of its original recruitment cost."""
    state = game["state"]
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    if not parser.valid_id(unit_id):
        return [parser.error("BAD_ID")]
    index = store.find_unit(state, unit_id)
    if index < 0:
        return [parser.error("NO_UNIT")]
    unit = state["units"][index]
    refund = unit["count"] * store.UNIT_COST[unit["type"]] // 4
    history.push(game)
    state["gold"] += refund
    store.remove_unit(state, index)
    return ["OK DISBAND %s %d %d" % (unit_id, refund, state["gold"])]
