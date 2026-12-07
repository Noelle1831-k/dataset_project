"""State transitions for ADD, STEP and HAZARD with strict validation guards."""

from parser import arity_ok, parse_id, parse_int
from store import MAX_HAZARDS, vehicle_score

SPEED_CAP = 5000


def _bounded(tok, lo, hi):
    val = parse_int(tok)
    if val is None:
        return ("ERR ARGS", None)
    if val < lo or val > hi:
        return ("ERR RANGE", None)
    return (None, val)


def apply_add(state, args):
    if not arity_ok(args, 4):
        return "ERR ARGS"
    vid = parse_id(args[0])
    if vid is None:
        return "ERR ID"
    err, accel = _bounded(args[1], 1, 100)
    if err is not None:
        return err
    err, handling = _bounded(args[2], 1, 100)
    if err is not None:
        return err
    err, mass = _bounded(args[3], 1, 100)
    if err is not None:
        return err
    outcome = state.add(vid, accel, handling, mass)
    if outcome != "OK":
        return outcome
    veh = state.find(vid)
    return "OK ADD %s %d" % (vid, veh.energy)


def apply_hazard(state, args):
    if not arity_ok(args, 2):
        return "ERR ARGS"
    err, sector = _bounded(args[0], 0, state.track_len)
    if err is not None:
        return "ERR SECTOR" if err == "ERR RANGE" else "ERR ARGS"
    err, level = _bounded(args[1], 1, 100)
    if err is not None:
        return "ERR RANGE" if err == "ERR RANGE" else "ERR ARGS"
    if len(state.hazards) >= MAX_HAZARDS and sector not in state.hazards:
        return "ERR RANGE"
    state.set_hazard(sector, level)
    return "OK HAZARD %d %d %d" % (sector, state.hazard_level(sector), len(state.hazards))


def apply_step(state, args):
    if not arity_ok(args, 4):
        return "ERR ARGS"
    vid = parse_id(args[0])
    if vid is None:
        return "ERR ID"
    veh = state.find(vid)
    if veh is None:
        return "ERR NOVEH"
    if veh.status == "FINISHED":
        return "ERR FINISHED"
    err, throttle = _bounded(args[1], 0, 100)
    if err is not None:
        return err
    err, steer = _bounded(args[2], -100, 100)
    if err is not None:
        return err
    err, boost = _bounded(args[3], 0, 1)
    if err is not None:
        return err

    eff = veh.accel + veh.handling // 4
    gain = (throttle * eff) // 100
    drag = veh.mass // 10 + veh.speed // 40
    nxt = veh.speed + gain - drag
    if nxt < 0:
        nxt = 0
    turn = abs(steer)
    if veh.handling < turn:
        nxt = nxt - turn // 25
        if nxt < 0:
            nxt = 0
    cost = 1 + throttle // 25 + turn // 50
    if veh.energy < cost:
        return "ERR ENERGY"
    veh.energy = veh.energy - cost
    if boost == 1 and veh.energy >= 10:
        nxt = nxt + veh.handling // 2 + 5
        veh.energy = veh.energy - 10
    if nxt > SPEED_CAP:
        nxt = SPEED_CAP
    veh.speed = nxt
    veh.pos = veh.pos + 1 + nxt // 100
    state.tick = state.tick + 1
    state.total_steps = state.total_steps + 1
    if veh.pos >= state.track_len:
        veh.pos = state.track_len
        if veh.status != "FINISHED":
            veh.status = "FINISHED"
            veh.finish_tick = state.tick
    else:
        veh.status = "RUNNING"
    level = state.hazard_level(veh.pos)
    if level > 0:
        veh.energy = veh.energy - level
        if veh.energy < 0:
            veh.energy = 0
        veh.speed = (veh.speed * (100 - level)) // 100
        veh.spins = veh.spins + 1
    return "OK STEP %s %d %d %d %s" % (vid, veh.pos, veh.speed, veh.energy, veh.status)


def apply_score(state, args):
    if not arity_ok(args, 1):
        return "ERR ARGS"
    vid = parse_id(args[0])
    if vid is None:
        return "ERR ID"
    veh = state.find(vid)
    if veh is None:
        return "ERR NOVEH"
    return "SCORE %s %d" % (vid, vehicle_score(veh, state.track_len))
