"""Inverse-operation undo log for the four state changing commands."""

import store


def record(state, kind, dev_id, vuln_id, cost):
    """Append one inverse action, evicting the oldest entry at capacity."""
    entries = state["undo"]
    if len(entries) >= store.MAX_UNDO:
        del entries[0]
    entries.append(
        {"kind": kind, "id": dev_id, "vid": vuln_id, "cost": cost}
    )


def depth(state):
    return len(state["undo"])


def has_entry(state):
    return len(state["undo"]) > 0


def apply_inverse(state, entry):
    """Replay the stored inverse of exactly one prior mutation."""
    kind = entry["kind"]
    if kind == "DEV":
        store.drop_device(state, entry["id"])
    elif kind == "VULN":
        store.drop_vuln(state, entry["vid"])
    elif kind == "PATCH":
        vuln = store.find_vuln(state, entry["vid"])
        if vuln is not None:
            vuln["patched"] = False
            state["budget"] += entry["cost"]
    elif kind == "ACCESS":
        store.drop_last_attempt(state, entry["id"])
    return kind


def undo(state):
    if not has_entry(state):
        return None
    entry = state["undo"].pop()
    return apply_inverse(state, entry)
