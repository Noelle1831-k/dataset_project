from parser import terrain_mul


def find_list(world, owner):
    out = []
    for tid in world.ids():
        rec = world.items[tid]
        if owner == "*" or rec["owner"] == owner:
            out.append((tid, rec))
    return out


def do_query(world, args):
    if len(args) != 1:
        return "ERR ARGS"
    owner = args[0]
    rows = find_list(world, owner)
    if len(rows) == 0:
        return "ERR NO_ID"
    troops = 0
    gold = 0
    for tid, rec in rows:
        troops += rec["troops"]
        gold += rec["gold"]
    return "QUERY " + owner + " " + str(len(rows)) + " " + str(troops) + " " + str(gold)


def do_state(world, args):
    if len(args) != 1:
        return "ERR ARGS"
    rec = world.get(args[0])
    if rec is None:
        return "ERR NO_ID"
    parts = ["STATE", args[0], rec["owner"], rec["terrain"]]
    parts.append(str(rec["troops"]))
    parts.append(str(rec["gold"]))
    parts.append(str(rec["power"]))
    return " ".join(parts)


def territory_total_power(rec):
    return (rec["troops"] * terrain_mul(rec["terrain"])) // 100


def owned_by(rec, owner):
    if owner == rec["owner"]:
        return True
    return False
