from parser import parse_nonneg, terrain_cost, terrain_mul, unit_mul, is_terrain, is_unit
from store import make_record, MAX_TERRITORIES


def do_init(world, hist, args):
    if len(args) == 0:
        hist.push("RESET", world.snapshot())
        world.reset()
        return "OK RESET"
    if len(args) != 5:
        return "ERR ARGS"
    tid, owner, terrain = args[0], args[1], args[2]
    ok_t, troops = parse_nonneg(args[3])
    ok_g, gold = parse_nonneg(args[4])
    if not ok_t or not ok_g:
        return "ERR RANGE"
    if not is_terrain(terrain):
        return "ERR TERRAIN"
    if world.get(tid) is not None:
        return "ERR DUP_ID"
    if world.count() >= MAX_TERRITORIES:
        return "ERR CAPACITY"
    hist.push("INIT", world.snapshot())
    world.turn += 1
    world.put(tid, make_record(owner, terrain, troops, gold, world.turn))
    return "OK INIT " + tid


def do_recruit(world, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    tid = args[0]
    ok_n, count = parse_nonneg(args[1])
    if not ok_n:
        return "ERR RANGE"
    if count <= 0:
        return "ERR RANGE"
    rec = world.get(tid)
    if rec is None:
        return "ERR NO_ID"
    cost = count * 2
    if rec["gold"] < cost:
        return "ERR GOLD"
    hist.push("RECRUIT", world.snapshot())
    world.turn += 1
    rec["gold"] = rec["gold"] - cost
    rec["troops"] = rec["troops"] + count
    rec["power"] = (rec["troops"] * terrain_mul(rec["terrain"])) // 100
    rec["turn"] = world.turn
    return "OK RECRUIT " + tid + " " + str(rec["troops"])


def do_move(world, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    src_id, dst_id = args[0], args[1]
    ok_c, count = parse_nonneg(args[2])
    if not ok_c or count <= 0:
        return "ERR RANGE"
    if src_id == dst_id:
        return "ERR SAME"
    src = world.get(src_id)
    dst = world.get(dst_id)
    if src is None or dst is None:
        return "ERR NO_ID"
    if src["owner"] != dst["owner"]:
        return "ERR OWNER"
    if src["troops"] < count:
        return "ERR TROOPS"
    cost = count * terrain_cost(dst["terrain"])
    if src["gold"] < cost:
        return "ERR GOLD"
    hist.push("MOVE", world.snapshot())
    world.turn += 1
    src["troops"] = src["troops"] - count
    src["gold"] = src["gold"] - cost
    dst["troops"] = dst["troops"] + count
    src["power"] = (src["troops"] * terrain_mul(src["terrain"])) // 100
    dst["power"] = (dst["troops"] * terrain_mul(dst["terrain"])) // 100
    src["turn"] = world.turn
    dst["turn"] = world.turn
    return "OK MOVE " + src_id + " " + dst_id + " " + str(src["troops"])


def do_attack(world, hist, args):
    if len(args) != 4:
        return "ERR ARGS"
    src_id, dst_id = args[0], args[1]
    ok_c, count = parse_nonneg(args[2])
    unit = args[3]
    if not ok_c or count <= 0:
        return "ERR RANGE"
    if not is_unit(unit):
        return "ERR UNIT"
    src = world.get(src_id)
    dst = world.get(dst_id)
    if src is None or dst is None:
        return "ERR NO_ID"
    if src_id == dst_id or src["owner"] == dst["owner"]:
        return "ERR OWNER"
    if src["troops"] < count:
        return "ERR TROOPS"
    attack_eff = (count * unit_mul(unit)) // 100
    defend_eff = (dst["troops"] * terrain_mul(dst["terrain"])) // 100
    if attack_eff <= 0:
        attack_eff = 1
    hist.push("ATTACK", world.snapshot())
    world.turn += 1
    result = "LOSS"
    if attack_eff > defend_eff:
        result = "WIN"
        plunder = dst["gold"] // 2
        dst["gold"] = dst["gold"] - plunder
        dst["owner"] = src["owner"]
        dst["troops"] = attack_eff - defend_eff
        src["troops"] = src["troops"] - count
        src["gold"] = src["gold"] + plunder
    else:
        losses = attack_eff // 2
        if losses > dst["troops"]:
            losses = dst["troops"]
        dst["troops"] = dst["troops"] - losses
        src["troops"] = src["troops"] - count
    src["power"] = (src["troops"] * terrain_mul(src["terrain"])) // 100
    dst["power"] = (dst["troops"] * terrain_mul(dst["terrain"])) // 100
    src["turn"] = world.turn
    dst["turn"] = world.turn
    return "OK ATTACK " + result + " " + dst_id + " " + str(dst["troops"])
