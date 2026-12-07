"""Undo snapshots, inverse replay and action logging."""

from store import clone_matches, clone_roster

MAX_HISTORY = 64


def begin(state, cmd, arg):
    """Capture the pre-mutation state so UNDO can replay it exactly."""
    snapshot = {
        "budget": state["budget"],
        "tick": state["tick"],
        "roster": clone_roster(state),
        "matches": clone_matches(state),
        "log_len": len(state["log"]),
        "cmd": cmd,
        "arg": arg,
    }
    state["history"].append(snapshot)
    if len(state["history"]) > MAX_HISTORY:
        state["history"].pop(0)
    return snapshot


def commit(state):
    """Record the mutation that was just applied."""
    if not state["history"]:
        return
    snapshot = state["history"][-1]
    entry = {
        "seq": len(state["log"]) + 1,
        "tick": state["tick"],
        "cmd": snapshot["cmd"],
        "arg": snapshot["arg"],
    }
    state["log"].append(entry)


def undo(state):
    """Restore the newest snapshot; return (cmd, arg) or None."""
    if len(state["history"]) == 0:
        return None
    snapshot = state["history"].pop()
    state["budget"] = snapshot["budget"]
    state["tick"] = snapshot["tick"]
    state["roster"] = snapshot["roster"]
    state["matches"] = list(snapshot["matches"])
    del state["log"][snapshot["log_len"]:]
    return (snapshot["cmd"], snapshot["arg"])


def log_lines(state):
    lines = []
    for entry in state["log"]:
        lines.append(
            "LOG %d %d %s %s"
            % (entry["seq"], entry["tick"], entry["cmd"], entry["arg"])
        )
    lines.append("END %d" % len(state["log"]))
    return lines


def history_depth(state):
    return len(state["history"])
