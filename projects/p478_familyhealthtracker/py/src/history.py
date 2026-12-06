"""Bounded undo log and inverse state replay."""

import store as data


def push_history(st, entry):
    st["history"].append(entry)
    if len(st["history"]) > data.HISTORY_LIMIT:
        st["history"].pop(0)


def _remove_vital(st, seq):
    index = len(st["vitals"]) - 1
    while index >= 0:
        if st["vitals"][index]["seq"] == seq:
            st["vitals"].pop(index)
            return
        index -= 1


def undo_last(st):
    if not st["history"]:
        return "ERR E_EMPTY"
    entry = st["history"].pop()
    kind = entry["type"]
    if kind == "M_ADD":
        if entry["mid"] in st["members"]:
            del st["members"][entry["mid"]]
    elif kind == "M_SET":
        current = st["members"].get(entry["mid"])
        if current is not None:
            current["name"] = entry["old_name"]
            current["age"] = entry["old_age"]
    elif kind == "M_DEL":
        st["members"][entry["mid"]] = {
            "id": entry["mid"], "name": entry["name"], "age": entry["age"],
        }
    elif kind == "V_ADD":
        _remove_vital(st, entry["seq"])
    elif kind == "G_SET":
        key = data.goal_key(entry["mid"], entry["kind"])
        if entry["had_old"]:
            st["goals"][key] = {
                "mid": entry["mid"], "kind": entry["kind"],
                "target": entry["old_target"], "deadline": entry["old_deadline"],
            }
        elif key in st["goals"]:
            del st["goals"][key]
    elif kind == "E_ADD":
        if entry["eid"] in st["events"]:
            del st["events"][entry["eid"]]
    elif kind == "E_DONE":
        current = st["events"].get(entry["eid"])
        if current is not None:
            current["done"] = False
            current["done_day"] = -1
    return "OK UNDO " + kind
