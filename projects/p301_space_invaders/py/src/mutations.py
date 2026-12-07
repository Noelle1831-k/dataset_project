"""Create / move / shoot / step state transitions and kill resolution."""

import parser
import store


def add_entity(w, tokens):
    """ADD <id> <kind> <x> <y> <hp> <score>."""
    if len(tokens) != 7:
        return "ERR ARGS"
    eid = tokens[1]
    if not parser.valid_id(eid):
        return "ERR SYNTAX"
    kind = tokens[2]
    if not parser.valid_kind(kind):
        return "ERR ARGS"
    if w.find(eid) is not None:
        return "ERR DUP"
    x, ok = parser.parse_int_arg(tokens, 3, 0, 98)
    if not ok:
        return "ERR RANGE"
    y, ok = parser.parse_int_arg(tokens, 4, 0, 98)
    if not ok:
        return "ERR RANGE"
    hp, ok = parser.parse_int_arg(tokens, 5, 0, 1000000)
    if not ok:
        return "ERR RANGE"
    score, ok = parser.parse_int_arg(tokens, 6, 0, 1000000)
    if not ok:
        return "ERR RANGE"
    if len(w.entities) >= store.MAX_ENTITIES:
        return "ERR LIMIT"
    w.entities.append(store.Entity(eid, kind, x, y, hp, score))
    return "OK ADD %s" % eid


def move_entity(w, tokens):
    """MOVE <id> <dx> <dy> with grid clamping."""
    if len(tokens) != 4:
        return "ERR ARGS"
    eid = tokens[1]
    if not parser.valid_id(eid):
        return "ERR SYNTAX"
    dx, ok = parser.parse_int_arg(tokens, 2, -50, 50)
    if not ok:
        return "ERR RANGE"
    dy, ok = parser.parse_int_arg(tokens, 3, -50, 50)
    if not ok:
        return "ERR RANGE"
    ent = w.find(eid)
    if ent is None:
        return "ERR NOTFOUND"
    if not ent.active:
        return "ERR INACTIVE"
    ent.x = w.clamp(ent.x + dx)
    ent.y = w.clamp_y(ent.y + dy)
    return "OK MOVE %s %d %d" % (eid, ent.x, ent.y)


def shoot(w, tokens):
    """SHOOT <id> <power> <dy>; spawns the next numbered projectile."""
    if len(tokens) != 4:
        return "ERR ARGS"
    eid = tokens[1]
    if not parser.valid_id(eid):
        return "ERR SYNTAX"
    power, ok = parser.parse_int_arg(tokens, 2, 1, 1000)
    if not ok:
        return "ERR RANGE"
    dy, ok = parser.parse_int_arg(tokens, 3, -10, 10)
    if not ok:
        return "ERR RANGE"
    if dy == 0:
        return "ERR ARGS"
    ent = w.find(eid)
    if ent is None:
        return "ERR NOTFOUND"
    if not ent.active:
        return "ERR INACTIVE"
    if len(w.shots) >= store.MAX_PROJECTILES:
        return "ERR LIMIT"
    pid = w.next_pid
    w.next_pid = pid + 1
    w.shots.append(store.Shot(pid, eid, ent.x, ent.y, dy, power))
    return "OK SHOOT %d" % pid


def pick_target(w, shot):
    """Lowest identifier active non-player entity at the shot point."""
    best = None
    for ent in w.entities:
        if not ent.active or ent.kind == "player":
            continue
        if ent.x != shot.x or ent.y != shot.y:
            continue
        if best is None or ent.eid < best.eid:
            best = ent
    return best


def resolve_step(w):
    """One tick: drift projectiles, damage targets, advance invasion line."""
    survivors = []
    for shot in w.shots:
        shot.y = shot.y + shot.dy
        if shot.y < 0 or shot.y >= w.height:
            continue
        target = pick_target(w, shot)
        if target is None:
            survivors.append(shot)
            continue
        target.hp = target.hp - shot.power
        if target.hp <= 0:
            target.hp = 0
            target.active = 0
            w.score = w.score + target.score
            w.kills = w.kills + 1
    w.shots = survivors
    for ent in w.entities:
        if not ent.active:
            continue
        if ent.kind != "alien":
            continue
        if ent.y >= w.height - 1:
            ent.active = 0
            w.losses = w.losses + 1
    return "OK STEP %d" % w.tick


def step(w, tokens):
    """STEP <n> advances n deterministic ticks."""
    if len(tokens) != 2:
        return "ERR ARGS"
    n, ok = parser.parse_int_arg(tokens, 1, 1, 50)
    if not ok:
        return "ERR RANGE"
    i = 0
    while i < n:
        w.tick = w.tick + 1
        resolve_step(w)
        i += 1
    return "OK STEP %d" % w.tick
