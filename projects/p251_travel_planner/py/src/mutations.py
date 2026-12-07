"""ADD / UPD / DEL state transitions with validation and invariant checks."""

import history
from parser import parse_int, parse_mode, valid_name

DIST_MIN, DIST_MAX = 1, 100000
COST_MIN, COST_MAX = 0, 100000000
MINS_MIN, MINS_MAX = 1, 1000000
TRAFFIC_MIN, TRAFFIC_MAX = 0, 10000

UPD_FIELDS = ("MODE", "DIST", "COST", "MINS", "TRAFFIC")


def check_int(token, low, high):
    """Parse one bounded integer argument, returning (value, error_code)."""
    value = parse_int(token)
    if value is None:
        return None, "ERR SYNTAX"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def build_leg(leg_id, src, dst, mode, dist, cost, mins, traffic):
    """Assemble the canonical leg record used by every command."""
    return {
        "id": leg_id,
        "src": src,
        "dst": dst,
        "mode": mode,
        "dist": dist,
        "cost": cost,
        "mins": mins,
        "traffic": traffic,
    }


def cmd_add(store, args):
    if len(args) != 8:
        return ["ERR ARGS"]
    leg_id, src, dst = args[0], args[1], args[2]
    if not valid_name(leg_id) or not valid_name(src) or not valid_name(dst):
        return ["ERR SYNTAX"]
    mode = parse_mode(args[3])
    if mode is None:
        return ["ERR SYNTAX"]
    if src == dst:
        return ["ERR RANGE"]
    dist, code = check_int(args[4], DIST_MIN, DIST_MAX)
    if code is not None:
        return [code]
    cost, code = check_int(args[5], COST_MIN, COST_MAX)
    if code is not None:
        return [code]
    mins, code = check_int(args[6], MINS_MIN, MINS_MAX)
    if code is not None:
        return [code]
    traffic, code = check_int(args[7], TRAFFIC_MIN, TRAFFIC_MAX)
    if code is not None:
        return [code]
    if store.has(leg_id):
        return ["ERR DUP_ID"]
    leg = build_leg(leg_id, src, dst, mode, dist, cost, mins, traffic)
    store.put(leg)
    history.record(store, "ADD", None, leg)
    return ["OK ADD " + leg_id]


def cmd_update(store, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    leg_id, field, token = args[0], args[1], args[2]
    if not valid_name(leg_id):
        return ["ERR SYNTAX"]
    if field not in UPD_FIELDS:
        return ["ERR FIELD"]
    if not store.has(leg_id):
        return ["ERR NOT_FOUND"]
    current = store.get(leg_id)
    updated = Store_clone(current)
    if field == "MODE":
        mode = parse_mode(token)
        if mode is None:
            return ["ERR SYNTAX"]
        updated["mode"] = mode
    else:
        limits = {
            "DIST": (DIST_MIN, DIST_MAX),
            "COST": (COST_MIN, COST_MAX),
            "MINS": (MINS_MIN, MINS_MAX),
            "TRAFFIC": (TRAFFIC_MIN, TRAFFIC_MAX),
        }
        low, high = limits[field]
        value, code = check_int(token, low, high)
        if code is not None:
            return [code]
        key = field.lower()
        updated[key] = value
    store.put(updated)
    history.record(store, "UPD", current, updated)
    return ["OK UPD " + leg_id]


def cmd_delete(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    leg_id = args[0]
    if not valid_name(leg_id):
        return ["ERR SYNTAX"]
    if not store.has(leg_id):
        return ["ERR NOT_FOUND"]
    current = store.get(leg_id)
    store.drop(leg_id)
    history.record(store, "DEL", current, None)
    return ["OK DEL " + leg_id]


def Store_clone(leg):
    """Small defensive copy so journal entries never alias live records."""
    return dict(leg)
