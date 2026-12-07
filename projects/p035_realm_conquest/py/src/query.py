from parser import parse_owner, terrain_name


def list_realms(store, args):
    if not store.active:
        return ["ERR UNINIT"]
    if len(args) > 1:
        return ["ERR ARG"]
    owner = -1
    if len(args) == 1:
        owner = parse_owner(args[0])
        if owner < 0:
            return ["ERR ARG"]
    rows = []
    for realm in store.realms:
        if owner >= 0 and realm.owner != owner:
            continue
        rows.append(realm)
    rows.sort(key=lambda realm: realm.rid)
    out = ["LIST " + str(len(rows))]
    for realm in rows:
        line = str(realm.rid) + " " + realm.name + " " + terrain_name(realm.terrain)
        line += " " + str(realm.owner) + " " + str(realm.troops)
        line += " " + str(realm.gold) + " " + str(realm.defense)
        out.append(line)
    return out


def find_owned(store):
    owned = []
    for realm in store.realms:
        if realm.owner == 1:
            owned.append(realm)
    return owned
