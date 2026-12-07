"""State transitions: spawn, movement, creature combat and power-up usage."""

import parser
import store
import history
import query


def cmd_init(state, hist, args):
    if not parser.arity_ok(args, 1):
        return ["ERR SYNTAX"]
    size = parser.int_arg(args, 0)
    if size is None:
        return ["ERR INT"]
    if size < 1 or size > parser.MAX_CHAMBERS:
        return ["ERR RANGE"]
    if state.inited:
        return ["ERR STATE"]
    store.init_maze(state, size)
    return ["INIT %d hero=1" % size]


def cmd_spawn(state, hist, args):
    if not parser.arity_ok(args, 4):
        return ["ERR SYNTAX"]
    hero_id = parser.int_arg(args, 0)
    atk = parser.int_arg(args, 1)
    defense = parser.int_arg(args, 2)
    hp = parser.int_arg(args, 3)
    if hero_id is None or atk is None or defense is None or hp is None:
        return ["ERR INT"]
    if hero_id < 1 or hero_id > parser.MAX_HEROES:
        return ["ERR RANGE"]
    if atk < 1 or atk > 50 or defense < 0 or defense > 50 or hp < 1 or hp > 200:
        return ["ERR RANGE"]
    if store.find_hero(state, hero_id) is not None:
        return ["ERR HERO_EXISTS"]
    history.push_history(hist, state)
    store.add_hero(state, hero_id, atk, defense, hp)
    return ["SPAWN %d hp=%d" % (hero_id, hp)]


def cmd_move(state, hist, args):
    if not parser.arity_ok(args, 2):
        return ["ERR SYNTAX"]
    hero_id = parser.int_arg(args, 0)
    delta = parser.int_arg(args, 1)
    if hero_id is None or delta is None:
        return ["ERR INT"]
    if delta == 0 or delta < -63 or delta > 63:
        return ["ERR RANGE"]
    hero = store.find_hero(state, hero_id)
    if hero is None:
        return ["ERR NO_HERO"]
    if not hero["alive"]:
        return ["ERR DEAD"]
    history.push_history(hist, state)
    direction = 1 if delta > 0 else -1
    steps = delta if delta > 0 else -delta
    walked = 0
    while walked < steps:
        nxt = store.clamp_position(state, hero["pos"] + direction)
        if nxt == hero["pos"]:
            break
        hero["pos"] = nxt
        state.moves += 1
        walked += 1
        if state.cleared[nxt - 1]:
            continue
        dmg = query.trap_damage(state, nxt, hero["def"])
        hero["hp"] -= dmg
        if hero["hp"] <= 0:
            hero["hp"] = 0
            hero["alive"] = 0
            break
    return ["MOVE %d %d hp=%d alive=%d" % (hero_id, hero["pos"], hero["hp"], hero["alive"])]


def cmd_fight(state, hist, args):
    if not parser.arity_ok(args, 1):
        return ["ERR SYNTAX"]
    hero_id = parser.int_arg(args, 0)
    if hero_id is None:
        return ["ERR INT"]
    hero = store.find_hero(state, hero_id)
    if hero is None:
        return ["ERR NO_HERO"]
    if not hero["alive"]:
        return ["ERR DEAD"]
    idx = query.chamber_at(state, hero["pos"])
    if idx < 0:
        return ["ERR RANGE"]
    if state.cleared[idx]:
        return ["ERR ALREADY_CLEARED"]
    history.push_history(hist, state)
    danger = state.danger[idx]
    loot = state.loot[idx]
    hit = hero["atk"] - danger // 2
    if hit < 1:
        hit = 1
    rounds = (danger * 2 + hit - 1) // hit
    per_round = (danger + 1) // 2 - hero["def"] // 4
    if per_round < 1:
        per_round = 1
    taken = (rounds - 1) * per_round
    if taken >= hero["hp"]:
        hero["hp"] = 0
        hero["alive"] = 0
        return ["FIGHT %d dead=1 pos=%d rounds=%d" % (hero_id, hero["pos"], rounds)]
    hero["hp"] -= taken
    state.cleared[idx] = 1
    hero["score"] += loot * 10 + danger * 3
    state.loot_total += loot
    item = state.chamber_item[idx]
    hero["bag"][item] += 1
    return ["FIGHT %d cleared=%d hp=%d score=%d item=%s rounds=%d"
            % (hero_id, hero["pos"], hero["hp"], hero["score"],
               parser.item_name(item), rounds)]


def cmd_use(state, hist, args):
    if not parser.arity_ok(args, 2):
        return ["ERR SYNTAX"]
    hero_id = parser.int_arg(args, 0)
    if hero_id is None:
        return ["ERR INT"]
    slot = parser.item_index(args[1])
    if slot is None:
        return ["ERR SYNTAX"]
    hero = store.find_hero(state, hero_id)
    if hero is None:
        return ["ERR NO_HERO"]
    if not hero["alive"]:
        return ["ERR DEAD"]
    if hero["bag"][slot] < 1:
        return ["ERR NO_ITEM"]
    history.push_history(hist, state)
    hero["bag"][slot] -= 1
    if slot == 0:
        hero["hp"] = min(hero["maxhp"], hero["hp"] + 20)
    elif slot == 1:
        hero["atk"] = min(99, hero["atk"] + 2)
    else:
        hero["def"] = min(50, hero["def"] + 2)
    return ["USE %d %s hp=%d atk=%d def=%d left=%d"
            % (hero_id, parser.item_name(slot), hero["hp"],
               hero["atk"], hero["def"], hero["bag"][slot])]
