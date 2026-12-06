"""Bounded undo stack recording inverses of every successful mutation."""

import parser as P
import store as S

MAX_HISTORY = 64


def init_state(state):
    """Attach an empty history stack to a fresh store."""
    state["history"] = []


def record(state, entry):
    """Push one inverse record, dropping the oldest beyond the cap."""
    if entry is None:
        return
    stack = state["history"]
    stack.append(entry)
    while len(stack) > MAX_HISTORY:
        stack.pop(0)


def _restore_value(mon, field, raw):
    """Replay a textual snapshot back onto a record."""
    if field == "name":
        mon.name = raw
    elif field == "family":
        mon.family = raw
    elif field == "weakness":
        mon.weakness = raw
    else:
        value = P.parse_uint(raw)
        if value is None:
            return False
        if field == "tier":
            mon.tier = value
        elif field == "hp":
            mon.hp = value
        elif field == "atk":
            mon.atk = value
        elif field == "def":
            mon.def_ = value
        else:
            mon.reward = value
    return True


def undo(state):
    """Pop one record and invert its effect; returns (code, payload)."""
    stack = state["history"]
    if not stack:
        return "ERR", "UNDO"
    entry = stack.pop()
    op = entry["op"]
    mid = entry["mid"]
    remaining = len(stack)
    if op == "ADD":
        S.remove(state, mid)
    elif op == "UPDATE":
        mon = S.find(state, mid)
        if mon is None:
            return "ERR", "NOENT"
        _restore_value(mon, entry["field"], entry["old"])
    else:
        mon = S.find(state, mid)
        if mon is None:
            return "ERR", "NOENT"
        mon.defeated = False
        state["defeats"] -= 1
        state["total_reward"] -= entry["reward"]
    state["version"] += 1
    return "OK", "UNDO %s %d %d" % (op, mid, remaining)
