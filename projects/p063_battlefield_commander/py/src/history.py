"""Snapshot stack and inverse state replay for UNDO."""

from store import MAX_HISTORY


def snapshot_state(state):
    units = {}
    for unit_id, unit in state["units"].items():
        units[unit_id] = dict(unit)
    return {
        "initialized": state["initialized"],
        "gold": state["gold"], "supply": state["supply"],
        "morale": state["morale"], "turn": state["turn"],
        "battles": state["battles"], "wins": state["wins"],
        "losses": state["losses"], "units": units,
    }


def push_snapshot(state):
    stack = state["history"]
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(snapshot_state(state))


def apply_snapshot(state, snap):
    state["initialized"] = snap["initialized"]
    state["gold"] = snap["gold"]
    state["supply"] = snap["supply"]
    state["morale"] = snap["morale"]
    state["turn"] = snap["turn"]
    state["battles"] = snap["battles"]
    state["wins"] = snap["wins"]
    state["losses"] = snap["losses"]
    units = {}
    for unit_id, unit in snap["units"].items():
        units[unit_id] = dict(unit)
    state["units"] = units


def undo(state, count):
    stack = state["history"]
    if not stack:
        return "ERR E_NOHISTORY"
    take = count
    if take > len(stack):
        take = len(stack)
    target = stack[len(stack) - take]
    apply_snapshot(state, target)
    del stack[len(stack) - take:]
    return "OK UNDO " + str(take) + " " + str(state["turn"])
