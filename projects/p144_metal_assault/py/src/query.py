"""Read-only reports: per-entity lookups, contact list, ranking, world state."""

import parser
import ranking
import store


def soldier_report(world, sid):
    soldier = store.find_soldier(world, sid)
    if soldier is None:
        return "ERR NOT_FOUND"
    return "SOLDIER id=%d hp=%d ammo=%d tier=%d score=%d shots=%d kills=%d" % (
        soldier["id"], soldier["hp"], soldier["ammo"], soldier["tier"],
        soldier["score"], soldier["shots"], soldier["kills"],
    )


def enemy_report(world, eid):
    enemy = store.find_enemy(world, eid)
    if enemy is None:
        return "ERR NOT_FOUND"
    status = "ALIVE" if enemy["alive"] else "DEAD"
    return "ENEMY id=%d hp=%d max=%d threat=%d armor=%d status=%s" % (
        enemy["id"], enemy["hp"], enemy["maxhp"], enemy["threat"], enemy["armor"], status
    )


def list_report(world):
    living = store.living_enemies(world)
    ordered = ranking.sort_contacts(living)
    lines = ["LIST count=%d" % len(ordered)]
    for e in ordered:
        lines.append("CONTACT id=%d hp=%d threat=%d armor=%d" % (
            e["id"], e["hp"], e["threat"], e["armor"],
        ))
    return "\n".join(lines)


def state_report(world):
    living = store.living_enemies(world)
    kills = store.squad_kills(world)
    score = store.squad_score(world)
    return "STATE soldiers=%d alive_enemies=%d total_enemies=%d funds=%d kills=%d score=%d" % (
        len(world["soldiers"]), len(living), len(world["enemies"]),
        world["funds"], kills, score,
    )


def dispatch(world, tokens):
    if len(tokens) < 2:
        return "ERR ARGS"
    sub = tokens[1].upper()
    if sub == "SOLDIER":
        if len(tokens) != 3:
            return "ERR ARGS"
        ok, sid = parser.arg_int(tokens, 2)
        if not ok:
            return "ERR ARGS"
        return soldier_report(world, sid)
    if sub == "ENEMY":
        if len(tokens) != 3:
            return "ERR ARGS"
        ok, eid = parser.arg_int(tokens, 2)
        if not ok:
            return "ERR ARGS"
        return enemy_report(world, eid)
    if sub == "LIST":
        if len(tokens) != 2:
            return "ERR ARGS"
        return list_report(world)
    if sub == "RANK":
        if len(tokens) != 3:
            return "ERR ARGS"
        ok, k = parser.arg_int(tokens, 2)
        if not ok:
            return "ERR ARGS"
        if not parser.in_range(k, 1, 20):
            return "ERR RANGE"
        return ranking.rank_report(world, k)
    if sub == "STATE":
        if len(tokens) != 2:
            return "ERR ARGS"
        return state_report(world)
    return "ERR ARGS"
