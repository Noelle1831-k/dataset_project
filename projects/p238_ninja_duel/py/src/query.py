def duel_ninjas(store, duel):
    found = []
    for nid in store.ninjas:
        ninja = store.ninjas[nid]
        if ninja.duel == duel:
            found.append(ninja)
    return found


def living_in_duel(store, duel):
    found = []
    for ninja in duel_ninjas(store, duel):
        if ninja.hp > 0:
            found.append(ninja)
    return found


def handle_state(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    ninja = store.find(args[0])
    if ninja is None:
        return "ERR NO_NINJA"
    line = "STATE %s d%d %d %d %d %s %d %d %d" % (
        ninja.nid, ninja.duel, ninja.hp, ninja.stamina,
        ninja.atk, ninja.stance, ninja.x, ninja.y, ninja.seq)
    return line
