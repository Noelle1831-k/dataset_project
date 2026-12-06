"""State transitions: initialisation, tower reconfiguration and dice drops."""

import history
import parser
import store as store_mod


def roll_faces(state, count):
    sides = state["sides"]
    levels = state["levels"]
    faces = []
    for _ in range(count):
        raw = store_mod.next_rng(state)
        face = (raw % sides) + 1
        drift = 0
        level = 0
        while level < levels:
            step = store_mod.next_rng(state)
            kind = step % 3
            if kind == 0:
                drift += 1
            elif kind == 1:
                drift -= 1
            if drift > 2 or drift < -2:
                break
            level += 1
        face += drift
        if face < 1:
            face = 1
        elif face > sides:
            face = sides
        faces.append(face)
    return faces


def cmd_init(state, values):
    if values is None:
        return ["ERR BAD_ARGS"]
    sides, dice, levels, seed = values
    err = parser.config_error(sides, dice, levels)
    if err is not None:
        return ["ERR " + err]
    if not parser.in_range(seed, 1, parser.MAX_SEED):
        return ["ERR BAD_RANGE"]
    fresh = store_mod.make_store(sides, dice, levels, seed)
    fresh["inited"] = True
    state.clear()
    state.update(fresh)
    return ["OK INIT %d %d %d" % (sides, dice, levels)]


def cmd_config(state, values):
    if values is None:
        return ["ERR BAD_ARGS"]
    sides, dice, levels = values
    err = parser.config_error(sides, dice, levels)
    if err is not None:
        return ["ERR " + err]
    history.push(state, "CONFIG", sides)
    store_mod.apply_config(state, sides, dice, levels)
    return ["OK CONFIG %d %d %d" % (sides, dice, levels)]


def cmd_drop(state, tokens):
    if len(tokens) > 2:
        return ["ERR BAD_ARGS"]
    count = state["dice"]
    if len(tokens) == 2:
        parsed = parser.parse_int(tokens[1])
        if parsed is None:
            return ["ERR BAD_ARGS"]
        if not parser.in_range(parsed, 1, parser.MAX_DICE):
            return ["ERR BAD_RANGE"]
        count = parsed
    if store_mod.is_full(state):
        return ["ERR FULL"]
    history.push(state, "DROP", state["next_id"])
    faces = roll_faces(state, count)
    roll = store_mod.add_roll(state, faces)
    body = ",".join([str(face) for face in faces])
    return ["ROLL %d %s TOTAL %d" % (roll["id"], body, roll["total"])]
