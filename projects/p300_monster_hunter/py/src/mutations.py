"""Roster mutations: registration, tracking, strikes and escapes."""

import history
from parser import err, in_range, parse_args
from store import (
    MAX_ID,
    STATUS_ACTIVE,
    STATUS_HUNTED,
    find_monster,
    remove_monster,
)


def handle_add(world, tokens):
    args = parse_args(tokens, 5)
    if args is None:
        return err("ARGS")

    monster_id, zone, threat, hp, reward = args
    if not in_range(monster_id, 1, MAX_ID):
        return err("RANGE")
    if not in_range(zone, 1, 9) or not in_range(threat, 1, 5):
        return err("RANGE")
    if not in_range(hp, 1, 100000) or not in_range(reward, 0, MAX_ID):
        return err("RANGE")
    if find_monster(world, monster_id) is not None:
        return err("DUP")
    if len(world.roster) >= world.capacity:
        return err("FULL")

    history.record(world)
    world.roster.append(
        {
            "id": monster_id,
            "zone": zone,
            "threat": threat,
            "hp": hp,
            "reward": reward,
            "status": STATUS_ACTIVE,
        }
    )
    return ["OK ADD %d" % monster_id]


def handle_track(world, tokens):
    args = parse_args(tokens, 1)
    if args is None:
        return err("ARGS")

    monster_id = args[0]
    mon = find_monster(world, monster_id)
    if mon is None:
        return err("NOT_FOUND")
    if mon["status"] != STATUS_ACTIVE:
        return err("STATE")

    history.record(world)
    mon["tracked"] = mon.get("tracked", 0) + 1
    world.tracks += 1
    return ["OK TRACK %d %d" % (monster_id, mon["tracked"])]


def handle_strike(world, tokens):
    args = parse_args(tokens, 2)
    if args is None:
        return err("ARGS")

    monster_id, damage = args
    if not in_range(damage, 1, 100000):
        return err("RANGE")
    mon = find_monster(world, monster_id)
    if mon is None:
        return err("NOT_FOUND")
    if mon["status"] != STATUS_ACTIVE:
        return err("STATE")

    history.record(world)
    applied = damage
    if applied > mon["hp"]:
        applied = mon["hp"]
    mon["hp"] -= applied
    world.total_damage += applied

    if mon["hp"] <= 0:
        mon["hp"] = 0
        mon["status"] = STATUS_HUNTED
        world.hunted += 1
        bounty = mon["reward"] + mon["threat"] * 100
        world.total_reward += bounty
        return ["HIT %d %d %d" % (monster_id, 0, bounty)]

    return ["HIT %d %d %d" % (monster_id, mon["hp"], 0)]


def handle_escape(world, tokens):
    args = parse_args(tokens, 1)
    if args is None:
        return err("ARGS")

    monster_id = args[0]
    mon = find_monster(world, monster_id)
    if mon is None:
        return err("NOT_FOUND")
    if mon["status"] != STATUS_ACTIVE:
        return err("STATE")

    history.record(world)
    remove_monster(world, monster_id)
    world.escaped += 1
    return ["OK ESCAPE %d" % monster_id]
