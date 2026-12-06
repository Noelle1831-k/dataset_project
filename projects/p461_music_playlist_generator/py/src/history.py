"""Undo stack holding inverse descriptions of every state transition."""

from store import MAX_HISTORY, get_song, remove_playlist, restore_song, set_field


def record(store, entry):
    store["history"].append(entry)
    while len(store["history"]) > MAX_HISTORY:
        store["history"].pop(0)


def depth(store):
    return len(store["history"])


def apply_inverse(store, entry):
    op = entry["op"]
    if op == "ADD":
        store["songs"].pop(entry["id"], None)
    elif op == "UPD":
        song = get_song(store, entry["id"])
        if song is not None:
            set_field(song, entry["field"], entry["old"])
    elif op == "DEL":
        restore_song(store, entry["song"], entry["placements"])
    elif op == "GEN":
        remove_playlist(store, entry["pid"])
    return op


def cmd_undo(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    if not store["history"]:
        return "ERR EMPTY"
    entry = store["history"].pop()
    op = apply_inverse(store, entry)
    return "OK UNDO " + op
