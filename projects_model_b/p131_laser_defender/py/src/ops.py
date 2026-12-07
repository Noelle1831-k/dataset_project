"""Stateful game rules: spawning, firing, shields, and tick advancement."""

from domain import BARRIER_LIMIT, CHARGE_LIMIT, HULL_LIMIT, Enemy
from registry import Registry


def spawn(state, ident, hp, armor, lane, speed):
    if not state.active():
        return "ERR STATE arena unavailable", []
    enemy = Enemy(ident, hp, armor, lane, speed)
    err = Registry(state).add(enemy)
    if err:
        return err, []
    return None, ["OK SPAWN id=%s hp=%d armor=%d lane=%d distance=%d" %
                  (ident, hp, armor, lane, enemy.distance)]


def fire(state, ident, power, focus):
    if not state.active():
        return "ERR STATE arena unavailable", []
    enemy = Registry(state).get(ident)
    if enemy is None:
        return "ERR NOT_FOUND id=" + ident, []
    state.shots += 1
    damage = state.laser * 2 + power + (4 if focus else 0) - enemy.armor
    if damage <= 0:
        return None, ["MISS id=%s damage=0 hp=%d" % (ident, enemy.hp)]
    state.hits += 1
    applied = min(damage, enemy.hp)
    state.damage += applied
    enemy.hp -= damage
    if enemy.hp > 0:
        return None, ["HIT id=%s damage=%d hp=%d" % (ident, damage, enemy.hp)]
    Registry(state).remove(ident)
    state.kills += 1
    state.salvage += 1
    state.score += enemy.max_hp + enemy.armor * 2 + enemy.speed * 4
    state.laser = min(5, 1 + state.kills // 3)
    state.shield_level = min(3, 1 + state.kills // 5)
    return None, ["KILL id=%s damage=%d score=%d laser=%d shield=%d" %
                  (ident, damage, state.score, state.laser, state.shield_level)]


def shield(state, mode, amount):
    if not state.active():
        return "ERR STATE arena unavailable", []
    if mode == "RAISE":
        state.barrier = min(BARRIER_LIMIT, state.barrier + amount)
        return None, ["OK SHIELD mode=RAISE barrier=%d" % state.barrier]
    if mode == "DEFLECT":
        state.charges = min(CHARGE_LIMIT, state.charges + amount)
        return None, ["OK SHIELD mode=DEFLECT charges=%d" % state.charges]
    repaired = min(amount, state.barrier // 2, HULL_LIMIT - state.hull)
    if repaired <= 0:
        return "ERR RESOURCE recharge unavailable", []
    state.barrier -= repaired * 2
    state.hull += repaired
    return None, ["OK SHIELD mode=RECHARGE hull=%d barrier=%d repaired=%d" %
                  (state.hull, state.barrier, repaired)]


def tick(state, count):
    if not state.active():
        return "ERR STATE arena unavailable", []
    events = []
    processed = 0
    while processed < count and not state.game_over:
        processed += 1
        state.tick += 1
        ordered = Registry(state).ordered()
        for enemy in ordered:
            enemy.distance = max(0, enemy.distance - enemy.speed)
        for enemy in ordered:
            if enemy.distance != 0:
                continue
            Registry(state).remove(enemy.ident)
            if state.charges > 0:
                state.charges -= 1
                state.deflects += 1
                events.append("EVENT DEFLECT id=%s tick=%d" % (enemy.ident, state.tick))
            else:
                raw = state.difficulty + enemy.armor + enemy.speed
                absorbed = min(state.barrier, raw)
                state.barrier -= absorbed
                state.hull = max(0, state.hull - (raw - absorbed))
                state.breaches += 1
                state.score = max(0, state.score - 10)
                events.append("EVENT BREACH id=%s damage=%d absorbed=%d hull=%d" %
                              (enemy.ident, raw, absorbed, state.hull))
        state.barrier = min(BARRIER_LIMIT, state.barrier + state.shield_level)
        if state.hull == 0:
            state.game_over = True
    status = "DOWN" if state.game_over else "ACTIVE"
    events.append("OK TICK ticks=%d tick=%d hull=%d barrier=%d enemies=%d game=%s" %
                  (processed, state.tick, state.hull, state.barrier, len(state.enemies), status))
    return None, events
