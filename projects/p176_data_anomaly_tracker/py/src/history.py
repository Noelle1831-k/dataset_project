"""Undo history using complete deterministic state snapshots."""
import copy

MAX_HISTORY = 50


def snapshot(state):
    if not state["snapshots"]:
        state["snapshots"] = []
    if len(state["snapshots"]) >= MAX_HISTORY:
        state["snapshots"].pop(0)
    saved = {
        "series": copy.deepcopy(state["series"]),
        "anomalies": copy.deepcopy(state["anomalies"]),
        "next_anomaly": state["next_anomaly"],
    }
    state["snapshots"].append(saved)


def undo(state):
    if not state["snapshots"]:
        return "ERR STATE"
    saved = state["snapshots"].pop()
    state["series"] = saved["series"]
    state["anomalies"] = saved["anomalies"]
    state["next_anomaly"] = saved["next_anomaly"]
    return "OK UNDO"


def history_depth(state):
    total = 0
    for _ in state["snapshots"]:
        total += 1
    return total
