"""Undo stack: inverse records and state replay."""

import parser
import store as store_mod

K_ADD = 1
K_DEL = 2
K_UPDATE = 3
K_PREF = 4

KIND_NAME = {
    K_ADD: "add",
    K_DEL: "del",
    K_UPDATE: "update",
    K_PREF: "pref",
}


def push_record(store, record):
    """Stack one inverse record, discarding the oldest at capacity."""
    if len(store["hist"]) >= store_mod.MAX_HISTORY:
        store["hist"].pop(0)
    store["hist"].append(record)


def restore_field(game, field, old_int, old_str):
    """Write the pre-mutation value back onto a live record."""
    if field == parser.F_NAME:
        game["name"] = old_str
    elif field == parser.F_MINP:
        game["minp"] = old_int
    elif field == parser.F_MAXP:
        game["maxp"] = old_int
    elif field == parser.F_DUR:
        game["dur"] = old_int
    elif field == parser.F_CX:
        game["cx"] = old_int
    elif field == parser.F_RATING:
        game["rating"] = old_int
    elif field == parser.F_THEME:
        game["theme"] = old_str


def undo_add(store, record):
    """Roll back a creation by deleting the created key."""
    store_mod.remove_game(store, record["id"])


def undo_delete(store, record):
    """Roll back a deletion by re-inserting the snapshot."""
    store_mod.insert_game(store, record["snapshot"])


def undo_update(store, record):
    """Roll back a field mutation, ignoring keys no longer present."""
    game = store_mod.find_game(store, record["id"])
    if game is None:
        return False
    restore_field(game, record["field"], record["old_int"], record["old_str"])
    return True


def undo_pref(store, record):
    """Roll back the active preference tuple."""
    prefs = store["prefs"]
    saved = record["old_prefs"]
    prefs["players"] = saved[0]
    prefs["dur"] = saved[1]
    prefs["cx"] = saved[2]
    prefs["theme"] = record["old_theme"]
    return True


def cmd_undo(store):
    """Dispatch the inverse of the most recent successful transition."""
    if not store["hist"]:
        return ["ERR NO_HISTORY"]
    record = store["hist"].pop()
    kind = record["kind"]
    if kind == K_ADD:
        undo_add(store, record)
    elif kind == K_DEL:
        undo_delete(store, record)
    elif kind == K_UPDATE:
        undo_update(store, record)
    elif kind == K_PREF:
        undo_pref(store, record)
    store["undos"] += 1
    return ["OK UNDO " + KIND_NAME[kind]]
