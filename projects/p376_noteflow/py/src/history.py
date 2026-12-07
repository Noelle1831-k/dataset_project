import store


def record(state, entry):
    state["history"].append(entry)
    if len(state["history"]) > store.HISTORY_LIMIT:
        del state["history"][0]


def clear(state):
    state["history"].clear()


def undo_last(state):
    if not state["history"]:
        return None
    entry = state["history"].pop()
    action = entry["act"]
    if action == "ADD":
        store.remove_note_raw(state, entry["id"])
    elif action == "EDIT":
        state["notes"][entry["id"]] = store.clone_note(entry["note"])
    elif action == "REMOVE":
        store.add_note_raw(state, entry["note"])
        for other in entry["neighbors"]:
            if store.has_note(state, other):
                store.set_link_raw(state, entry["id"], other, 1)
    elif action == "LINK":
        store.set_link_raw(state, entry["a"], entry["b"], entry["prev"])
    else:
        return "UNKNOWN"
    return action
