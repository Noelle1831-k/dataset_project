import parser
import store as st


def spawn(store, hist, args):
    if len(args) != 6:
        return "ERR ARGS"
    nid = args[0]
    if not parser.valid_id(nid):
        return "ERR ARGS"
    if store.find(nid) is not None:
        return "ERR DUP_ID"
    duel = parser.parse_duel(args[1], store.duels)
    if duel is None:
        return "ERR NO_DUEL"
    hp = parser.parse_int(args[2])
    stamina = parser.parse_int(args[3])
    atk = parser.parse_int(args[4])
    if hp is None or stamina is None or atk is None:
        return "ERR ARGS"
    if hp < 1 or hp > st.MAX_HP or stamina < 1 or stamina > st.MAX_STAMINA:
        return "ERR RANGE"
    if atk < 1 or atk > st.MAX_ATK:
        return "ERR RANGE"
    stance = parser.parse_stance(args[5])
    if stance is None:
        return "ERR STANCE"
    if store.count() >= st.MAX_NINJAS:
        return "ERR FULL"
    hist.record(store)
    ninja = st.Ninja(nid, duel, hp, stamina, atk, stance, store.seq)
    store.add(ninja)
    return "OK SPAWN %s %d %d %d %s" % (nid, hp, stamina, atk, stance)


def move(store, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    ninja = store.find(args[0])
    if ninja is None:
        return "ERR NO_NINJA"
    dx = parser.parse_int(args[1])
    dy = parser.parse_int(args[2])
    if dx is None or dy is None:
        return "ERR ARGS"
    if ninja.stamina < 3:
        return "ERR STAMINA"
    nx = ninja.x + dx
    ny = ninja.y + dy
    if nx < 0 or nx >= st.GRID or ny < 0 or ny >= st.GRID:
        return "ERR BOUNDS"
    hist.record(store)
    ninja.x = nx
    ninja.y = ny
    ninja.stamina -= 3
    return "OK MOVE %s %d %d %d" % (ninja.nid, nx, ny, ninja.stamina)


def strike(store, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    attacker = store.find(args[0])
    target = store.find(args[1])
    if attacker is None or target is None:
        return "ERR NO_NINJA"
    if attacker.nid == target.nid:
        return "ERR SELF"
    if attacker.hp <= 0 or target.hp <= 0:
        return "ERR DOWN"
    if attacker.duel != target.duel:
        return "ERR DUEL_MISMATCH"
    power = parser.parse_int(args[2])
    if power is None:
        return "ERR ARGS"
    if power < 1 or power > 20:
        return "ERR RANGE"
    if attacker.stamina < power:
        return "ERR STAMINA"
    bonus = st.STANCE_BONUS[attacker.stance]
    dist = max(abs(attacker.x - target.x), abs(attacker.y - target.y))
    dmg = power * attacker.atk // 10 + bonus
    if dist <= 1:
        dmg = dmg * 2
    hist.record(store)
    applied = dmg
    if applied > target.hp:
        applied = target.hp
    target.hp -= applied
    attacker.stamina -= power
    target.stamina += 1
    if target.stamina > st.MAX_STAMINA:
        target.stamina = st.MAX_STAMINA
    store.strikes += 1
    store.dmg_sum += applied
    return "OK STRIKE %s %s %d %d" % (attacker.nid, target.nid, applied, target.hp)


def reset(store, hist):
    hist.record(store)
    store.remove_all()
    return "OK RESET"
