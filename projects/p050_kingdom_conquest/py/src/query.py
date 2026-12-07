"""Read-only projections of the kingdom state."""

import parser
import store


def resources(kingdom):
    return ["RES gold=%d food=%d wood=%d" % (kingdom.gold, kingdom.food, kingdom.wood)]


def army(kingdom):
    total = kingdom.army_total()
    power = kingdom.combat_power()
    line = "ARMY infantry=%d archer=%d cavalry=%d total=%d power=%d cap=%d defense=%d" % (
        kingdom.army["infantry"],
        kingdom.army["archer"],
        kingdom.army["cavalry"],
        total,
        power,
        kingdom.army_cap(),
        kingdom.wall_defense(),
    )
    return [line]


def buildings(kingdom):
    line = "BUILD farm=%d mine=%d barracks=%d wall=%d" % (
        kingdom.buildings["farm"],
        kingdom.buildings["mine"],
        kingdom.buildings["barracks"],
        kingdom.buildings["wall"],
    )
    return [line]


def state(kingdom):
    line = "STATE gold=%d food=%d wood=%d tick=%d farm=%d mine=%d barracks=%d wall=%d" % (
        kingdom.gold,
        kingdom.food,
        kingdom.wood,
        kingdom.tick,
        kingdom.buildings["farm"],
        kingdom.buildings["mine"],
        kingdom.buildings["barracks"],
        kingdom.buildings["wall"],
    )
    line += " infantry=%d archer=%d cavalry=%d conquered=%d" % (
        kingdom.army["infantry"],
        kingdom.army["archer"],
        kingdom.army["cavalry"],
        kingdom.conquered_total(),
    )
    return [line]


def target(kingdom, target_id):
    found = kingdom.find_target(target_id)
    if found is None:
        return ["ERR ID"]
    status = "conquered" if found["conquered"] else "free"
    return ["TARGET id=%d name=%s defense=%d loot=%d status=%s"
            % (found["id"], found["name"], found["defense"], found["loot"], status)]


def dispatch_query(kingdom, parts):
    if len(parts) == 2:
        topic = parts[1].lower()
        if topic == "res":
            return resources(kingdom)
        if topic == "army":
            return army(kingdom)
        if topic == "build":
            return buildings(kingdom)
        if topic == "state":
            return state(kingdom)
        return ["ERR ARG"]
    if len(parts) != 3:
        return ["ERR SYNTAX"]
    if parts[1].lower() != "target":
        return ["ERR ARG"]
    target_id = parser.parse_int(parts[2], 1, len(store.TARGET_TABLE))
    if target_id is None:
        return ["ERR ARG"]
    return target(kingdom, target_id)
