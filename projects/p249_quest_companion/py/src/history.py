"""Undo stack recording and inverse replay for state mutations."""
from store import find_objective, find_quest, remove_objective, remove_quest

MAX_HISTORY = 4096


def record(state, kind, quest_id, index=0):
    entry = {"kind": kind, "id": quest_id, "index": index}
    state["history"].append(entry)
    if len(state["history"]) > MAX_HISTORY:
        state["history"].pop(0)


def history_size(state):
    return len(state["history"])


def undo(state):
    stack = state["history"]
    if not stack:
        return None
    entry = stack.pop()
    kind = entry["kind"]
    quest_id = entry["id"]
    quest = find_quest(state, quest_id)
    if kind == "QUEST":
        remove_quest(state, quest_id)
    elif kind == "OBJ":
        if quest is not None:
            remove_objective(quest)
    elif kind == "DO":
        objective = find_objective(quest, entry["index"]) if quest else None
        if objective is not None:
            objective["done"] = False
    return entry


def last_action(state):
    if not state["history"]:
        return None
    return state["history"][-1]["kind"]
