"""Undo stack replay for NotebookMind mutations."""

from store import remove_idea, restore_idea, remove_link, set_link


def history_size(store):
    return len(store.history)


def undo_last(store):
    if not store.history:
        return "ERR EMPTY_HISTORY"
    entry = store.history.pop()
    action = entry["action"]
    if action == "CREATE":
        remove_idea(store, entry["idea"]["id"])
    elif action == "UPDATE":
        restore_idea(store, entry["old"])
    elif action == "DELETE":
        restore_idea(store, entry["idea"])
    elif action == "LINK":
        if entry["existed"]:
            set_link(store, entry["left"], entry["right"], entry["old"])
        else:
            remove_link(store, entry["left"], entry["right"])
    else:
        return "ERR CMD"
    return "OK UNDO " + action
