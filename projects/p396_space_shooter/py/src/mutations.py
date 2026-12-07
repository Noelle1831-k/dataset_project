"""State transitions: level setup, spawning, movement, volleys, upgrades."""

from parser import err, in_range, kind_index, module_index, parse_int, valid_id
from store import MAX_ENEMIES, find_enemy, setup_level


def handle_init(game, history, tokens):
    if len(tokens) != 2:
        return [err("ARGS")]
    level = parse_int(tokens[1])
    if not in_range(level, 1, 50):
        return [err("RANGE")]
    count = setup_level(game, level)
    history.clear()
    return [f"OK INIT {level} {count}"]


def handle_spawn(game, history, tokens):
    if len(tokens) != 7:
        return [err("ARGS")]
    eid = tokens[1]
    kind = kind_index(tokens[2])
    x = parse_int(tokens[3])
    y = parse_int(tokens[4])
    hp = parse_int(tokens[5])
    bounty = parse_int(tokens[6])
    if not valid_id(eid) or kind < 0:
        return [err("ARGS" if not valid_id(eid) else "KIND")]
    if not in_range(x, -500, 500) or not in_range(y, -500, 500):
        return [err("RANGE")]
    if not in_range(hp, 1, 10000) or not in_range(bounty, 0, 10000):
        return [err("RANGE")]
    if find_enemy(game, eid) is not None:
        return [err("DUP")]
    if len(game.enemies) >= MAX_ENEMIES:
        return [err("FULL")]
    history.record(game)
    game.enemies.append({
        "id": eid,
        "kind": kind,
        "x": x,
        "y": y,
        "hp": hp,
        "bounty": bounty,
        "alive": True,
    })
    return [f"OK SPAWN {eid}"]


def handle_move(game, history, tokens):
    if len(tokens) != 4:
        return [err("ARGS")]
    eid = tokens[1]
    dx = parse_int(tokens[2])
    dy = parse_int(tokens[3])
    if not valid_id(eid) or dx is None or dy is None:
        return [err("ARGS")]
    if not in_range(dx, -50, 50) or not in_range(dy, -50, 50):
        return [err("RANGE")]
    enemy = find_enemy(game, eid)
    if enemy is None or not enemy["alive"]:
        return [err("NOTFOUND")]
    nx = enemy["x"] + dx
    ny = enemy["y"] + dy
    if not in_range(nx, -500, 500) or not in_range(ny, -500, 500):
        return [err("BOUNDS")]
    history.record(game)
    enemy["x"] = nx
    enemy["y"] = ny
    return [f"OK MOVE {eid} {nx} {ny}"]


def handle_fire(game, history, tokens):
    if len(tokens) != 4:
        return [err("ARGS")]
    x = parse_int(tokens[1])
    y = parse_int(tokens[2])
    damage = parse_int(tokens[3])
    if x is None or y is None or damage is None:
        return [err("ARGS")]
    if not in_range(x, -500, 500) or not in_range(y, -500, 500):
        return [err("RANGE")]
    if not in_range(damage, 1, 5000):
        return [err("RANGE")]
    history.record(game)
    game.shots += 1
    effective = damage + game.weapon * 5
    hits = 0
    destroyed = 0
    for enemy in game.enemies:
        if not enemy["alive"] or enemy["x"] != x or enemy["y"] != y:
            continue
        hits += 1
        enemy["hp"] -= effective
        if enemy["hp"] <= 0:
            enemy["alive"] = False
            game.kills += 1
            game.credits += enemy["bounty"]
            destroyed += 1
    return [f"OK FIRE {hits} {destroyed}"]


def handle_upgrade(game, history, tokens):
    if len(tokens) != 3:
        return [err("ARGS")]
    module = module_index(tokens[1])
    delta = parse_int(tokens[2])
    if module < 0:
        return [err("KIND")]
    if delta is None:
        return [err("ARGS")]
    if not in_range(delta, 1, 5):
        return [err("RANGE")]
    old = (game.weapon, game.shield, game.engine)[module]
    if old + delta > 10:
        return [err("RANGE")]
    cost = delta * (20 + 10 * old)
    if game.credits < cost:
        return [err("CREDITS")]
    history.record(game)
    game.credits -= cost
    if module == 0:
        game.weapon += delta
    elif module == 1:
        game.shield += delta
        game.max_hp += 50 * delta
        game.hp += 50 * delta
    else:
        game.engine += delta
    return [f"OK UPGRADE {tokens[1]} {old + delta} {cost}"]
