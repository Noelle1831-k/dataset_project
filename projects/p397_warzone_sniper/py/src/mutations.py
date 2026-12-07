"""State-changing commands: initialization, target CRUD and rifle shots."""

from parser import parse_int, valid_identifier, within
from store import ACTIVE, MAX_TARGETS, NEUTRALIZED, add_target, find_target
from store import reset_state
import history


def parse_target_args(args):
    """Validate the four-field target payload shared by ADD and UPDATE."""
    if len(args) != 4:
        return None, "ERR ARGS"
    if not valid_identifier(args[0]):
        return None, "ERR ID"
    priority = parse_int(args[1])
    distance = parse_int(args[2])
    value = parse_int(args[3])
    if priority is None or distance is None or value is None:
        return None, "ERR ARGS"
    if not within(priority, 1, 100) or not within(distance, 1, 1500):
        return None, "ERR RANGE"
    if not within(value, 0, 10000):
        return None, "ERR RANGE"
    return (args[0], priority, distance, value), None


def command_init(args, state, snapshots):
    """Reset the campaign and clear every undo snapshot."""
    if len(args) != 2:
        return ["ERR ARGS"]
    wind = parse_int(args[0])
    visibility = parse_int(args[1])
    if wind is None or visibility is None:
        return ["ERR ARGS"]
    if not within(wind, -20, 20) or not within(visibility, 1, 100):
        return ["ERR RANGE"]
    reset_state(state)
    history.clear(snapshots)
    state["initialized"] = True
    state["wind"] = wind
    state["visibility"] = visibility
    return ["OK INIT wind=%d vis=%d ammo=%d alert=%d score=%d" %
            (wind, visibility, state["ammo"], state["alert"], state["score"])]


def command_add(args, state, snapshots):
    """Insert a new active target after duplicate and capacity guards."""
    if not state["initialized"]:
        return ["ERR NOINIT"]
    if state["failed"]:
        return ["ERR FAILED"]
    parsed, error = parse_target_args(args)
    if error:
        return [error]
    target_id, priority, distance, value = parsed
    if find_target(state, target_id) >= 0:
        return ["ERR DUP"]
    if len(state["targets"]) >= MAX_TARGETS:
        return ["ERR FULL"]
    history.record(snapshots, state)
    add_target(state, target_id, priority, distance, value)
    return ["OK ADD " + target_id]


def command_update(args, state, snapshots):
    """Replace the mutable fields of one active target."""
    if not state["initialized"]:
        return ["ERR NOINIT"]
    if state["failed"]:
        return ["ERR FAILED"]
    parsed, error = parse_target_args(args)
    if error:
        return [error]
    target_id, priority, distance, value = parsed
    index = find_target(state, target_id)
    if index < 0:
        return ["ERR NOTFOUND"]
    if state["targets"][index]["status"] != ACTIVE:
        return ["ERR STATE"]
    history.record(snapshots, state)
    state["targets"][index]["priority"] = priority
    state["targets"][index]["distance"] = distance
    state["targets"][index]["value"] = value
    return ["OK UPDATE " + target_id]


def command_shot(args, state, snapshots):
    """Resolve one deterministic ballistic shot and mutate mission counters."""
    if not state["initialized"]:
        return ["ERR NOINIT"]
    if state["failed"]:
        return ["ERR FAILED"]
    if len(args) != 1 or not valid_identifier(args[0]):
        return ["ERR ARGS"]
    index = find_target(state, args[0])
    if index < 0:
        return ["ERR NOTFOUND"]
    target = state["targets"][index]
    if target["status"] != ACTIVE:
        return ["ERR STATE"]
    if state["ammo"] <= 0:
        return ["ERR NOAMMO"]
    history.record(snapshots, state)
    state["ammo"] -= 1
    state["shots"] += 1
    drift = abs(state["wind"]) * target["distance"] // 100
    bonus = state["visibility"] // 4
    effective = target["distance"] + drift - bonus
    is_hit = target["distance"] <= 1200 and effective <= 1000
    if is_hit:
        points = target["value"] + target["priority"] * 10
        points -= target["distance"] // 10 + abs(state["wind"]) * 5
        points = max(0, points)
        state["score"] += points
        state["hits"] += 1
        state["alert"] = max(0, state["alert"] - 1)
        target["status"] = NEUTRALIZED
        prefix = "HIT %s +%d" % (target["id"], points)
    else:
        state["score"] = max(0, state["score"] - 25)
        state["alert"] += 1
        if state["alert"] >= 5:
            state["failed"] = 1
        prefix = "MISS %s" % target["id"]
    return ["%s ammo=%d alert=%d score=%d failed=%d" %
            (prefix, state["ammo"], state["alert"], state["score"], state["failed"])]
