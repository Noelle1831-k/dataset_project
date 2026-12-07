from parser import parse_int, parse_terrain, parse_owner, terrain_factor, valid_name
from store import Realm, UNIT_LIMIT


def init_game(store, args):
    if len(args) != 1:
        return "ERR ARG"
    count = parse_int(args[0])
    if count is None or count < 1 or count > 500:
        return "ERR ARG"
    store.reset()
    for i in range(count):
        rid = i + 1
        terrain = (i * 2) % 3
        owner = (1, 2, 0)[i % 3]
        troops = 10 + (i * 7) % 16
        gold = 20 + (i * 11) % 30
        defense = 3 + i % 7
        realm = Realm(rid, "R" + str(rid), terrain, owner, troops, gold, defense)
        store.add(realm)
    return "OK INIT " + str(count)


def add_realm(store, args):
    if not store.active:
        return "ERR UNINIT"
    if len(args) != 7:
        return "ERR ARG"
    rid = parse_int(args[0])
    name = args[1]
    terrain = parse_terrain(args[2])
    owner = parse_owner(args[3])
    troops = parse_int(args[4])
    gold = parse_int(args[5])
    defense = parse_int(args[6])
    if rid is None or rid < 1 or rid > 1000000 or not valid_name(name):
        return "ERR ARG"
    if terrain < 0:
        return "ERR TERRAIN"
    if owner < 0:
        return "ERR OWNER"
    if troops is None or gold is None or defense is None:
        return "ERR ARG"
    if troops < 0 or troops > 1000000 or defense < 0 or defense > 1000000:
        return "ERR ARG"
    if gold < 0 or gold > 1000000000:
        return "ERR ARG"
    if store.find(rid) is not None:
        return "ERR DUP"
    if len(store.realms) >= 600:
        return "ERR ARG"
    store.remember()
    store.add(Realm(rid, name, terrain, owner, troops, gold, defense))
    store.turn += 1
    return "OK ADD " + str(rid)


def train(store, args):
    if not store.active:
        return "ERR UNINIT"
    if len(args) != 2:
        return "ERR ARG"
    rid = parse_int(args[0])
    units = parse_int(args[1])
    if rid is None or units is None or units < 1 or units > UNIT_LIMIT:
        return "ERR ARG"
    realm = store.find(rid)
    if realm is None:
        return "ERR ID"
    if realm.owner != 1:
        return "ERR OWNER"
    cost = units * 4
    if realm.gold < cost:
        return "ERR GOLD"
    store.remember()
    realm.gold -= cost
    realm.troops += units
    store.turn += 1
    return "OK TRAIN " + str(rid) + " " + str(units)


def move(store, args):
    if not store.active:
        return "ERR UNINIT"
    if len(args) != 3:
        return "ERR ARG"
    src_id = parse_int(args[0])
    dst_id = parse_int(args[1])
    units = parse_int(args[2])
    if src_id is None or dst_id is None or units is None:
        return "ERR ARG"
    if src_id == dst_id or units < 1 or units > UNIT_LIMIT:
        return "ERR ARG"
    src = store.find(src_id)
    dst = store.find(dst_id)
    if src is None or dst is None:
        return "ERR ID"
    if src.owner != 1:
        return "ERR OWNER"
    if src.troops < units:
        return "ERR TROOPS"
    store.remember()
    store.turn += 1
    src.troops -= units
    if dst.owner == src.owner:
        dst.troops += units
        return "OK MOVE REINFORCE " + str(dst_id) + " " + str(units)
    attack = units * 2
    defense = dst.troops + dst.defense * terrain_factor(dst.terrain)
    if attack > defense:
        survivors = (attack - defense) // 2
        if survivors < 1:
            survivors = 1
        dst.owner = src.owner
        dst.troops = survivors
        if dst.defense > 0:
            dst.defense -= 1
        return "OK MOVE CAPTURE " + str(dst_id) + " " + str(survivors)
    loss = attack // 2
    dst.troops -= loss
    if dst.troops < 0:
        dst.troops = 0
    return "OK MOVE REPEL " + str(dst_id) + " " + str(dst.troops)
