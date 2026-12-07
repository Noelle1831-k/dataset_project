"""Read-only queries: vehicle lookup, ordered listing and track summary."""

from parser import arity_ok, parse_id
from store import vehicle_score


def find_or_error(state, token):
    vid = parse_id(token)
    if vid is None:
        return (None, "ERR ID")
    veh = state.find(vid)
    if veh is None:
        return (None, "ERR NOVEH")
    return (veh, None)


def apply_query(state, args):
    if not arity_ok(args, 1):
        return "ERR ARGS"
    veh, err = find_or_error(state, args[0])
    if err is not None:
        return err
    score = vehicle_score(veh, state.track_len)
    return "VEH %s %d %d %d %d %d %d %d %s %d" % (
        veh.id, veh.pos, veh.speed, veh.energy, veh.accel,
        veh.handling, veh.mass, veh.spins, veh.status, score)


def list_rows(state):
    rows = []
    for vid in state.ids():
        veh = state.find(vid)
        rows.append("ROW %s %d %d %s" % (veh.id, veh.pos, veh.speed, veh.status))
    return rows


def apply_list(state, args):
    if not arity_ok(args, 0):
        return "ERR ARGS"
    rows = list_rows(state)
    return ["LIST %d" % len(rows)] + rows


def apply_track(state, args):
    if not arity_ok(args, 0):
        return "ERR ARGS"
    return "TRACK %d %d %d %d %d" % (
        state.track_len, state.base_energy, len(state.hazards),
        len(state.vehicles), state.tick)
