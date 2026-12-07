"""Bounded inverse-action stack for SONG, ADD, and DEL mutations."""

from store import find_song, insert_chord, remove_chord

MAX_HISTORY = 64


def push_history(store, entry):
    if len(store["history"]) >= MAX_HISTORY:
        store["history"].pop(0)
    store["history"].append(entry)


def record_song(store, song_id):
    push_history(store, {"kind": "song", "id": song_id})


def record_add(store, song_id):
    push_history(store, {"kind": "add", "id": song_id})


def record_del(store, song_id, position, chord):
    push_history(store, {
        "kind": "del",
        "id": song_id,
        "position": position,
        "chord": dict(chord),
    })


def undo_song(store, song_id):
    index = 0
    while index < len(store["songs"]):
        if store["songs"][index]["id"] == song_id:
            store["songs"].pop(index)
            return True
        index += 1
    return False


def cmd_undo(store, args):
    if len(args) != 0:
        return "ERR ARGS"
    if not store["history"]:
        return "ERR EMPTY_HISTORY"
    entry = store["history"].pop()
    song = find_song(store, entry["id"])
    if song is None:
        return "ERR NO_SONG"
    if entry["kind"] == "song":
        if not undo_song(store, entry["id"]):
            return "ERR NO_SONG"
        return "UNDO SONG " + entry["id"]
    if entry["kind"] == "add":
        if not song["chords"]:
            return "ERR INDEX"
        song["chords"].pop()
        return "UNDO ADD " + entry["id"]
    if entry["kind"] == "del":
        if not insert_chord(song, entry["position"], entry["chord"]):
            return "ERR CAPACITY"
        return "UNDO DEL " + entry["id"]
    return "ERR HISTORY"
