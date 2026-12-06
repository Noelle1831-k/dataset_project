"""State transitions for songs and playlist generation."""

from history import record
from parser import int_in, valid_id, valid_word
from store import (
    MAX_PLAYLISTS,
    add_playlist,
    add_song,
    get_playlist,
    get_song,
    make_playlist,
    make_song,
    playlist_total,
    remove_song,
)
from ranking import rank_songs

WORD_FIELDS = ("title", "genre", "mood")
NUM_FIELDS = {"energy": (0, 100), "dur": (1, 3600), "pop": (0, 100)}


def cmd_add(store, args):
    if len(args) != 8:
        return "ERR ARGS"
    sid = args[1]
    if not valid_id(sid):
        return "ERR ID"
    title, genre, mood = args[2], args[3], args[4]
    if not valid_word(title) or not valid_word(genre) or not valid_word(mood):
        return "ERR ARGS"
    energy = int_in(args[5], 0, 100)
    dur = int_in(args[6], 1, 3600)
    pop = int_in(args[7], 0, 100)
    if energy is None or dur is None or pop is None:
        return "ERR VALUE"
    if get_song(store, sid) is not None:
        return "ERR DUP"
    song = make_song(sid, title, genre, mood, energy, dur, pop)
    if not add_song(store, song):
        return "ERR FULL"
    record(store, {"op": "ADD", "id": sid})
    return "OK ADD " + sid


def cmd_upd(store, args):
    if len(args) != 4:
        return "ERR ARGS"
    sid, field, raw = args[1], args[2], args[3]
    if not valid_id(sid):
        return "ERR ID"
    song = get_song(store, sid)
    if song is None:
        return "ERR NOTFOUND"
    kind = "word"
    if field in WORD_FIELDS:
        if not valid_word(raw):
            return "ERR VALUE"
        value = raw
    elif field in NUM_FIELDS:
        low, high = NUM_FIELDS[field]
        value = int_in(raw, low, high)
        if value is None:
            return "ERR VALUE"
        kind = "num"
    else:
        return "ERR FIELD"
    old = song[field]
    song[field] = value
    record(store, {"op": "UPD", "id": sid, "field": field, "old": old, "kind": kind})
    return "OK UPD " + sid + " " + field


def cmd_del(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    sid = args[1]
    if not valid_id(sid):
        return "ERR ID"
    removed = remove_song(store, sid)
    if removed is None:
        return "ERR NOTFOUND"
    record(
        store,
        {
            "op": "DEL",
            "id": sid,
            "song": removed["song"],
            "placements": removed["placements"],
        },
    )
    return "OK DEL " + sid


def cmd_gen(store, args):
    if len(args) != 6:
        return "ERR ARGS"
    pid, name = args[1], args[2]
    if not valid_id(pid):
        return "ERR ID"
    if not valid_word(name):
        return "ERR ARGS"
    mood, genre = args[3], args[4]
    if mood != "any" and not valid_word(mood):
        return "ERR ARGS"
    if genre != "any" and not valid_word(genre):
        return "ERR ARGS"
    count = int_in(args[5], 1, 50)
    if count is None:
        return "ERR VALUE"
    if get_playlist(store, pid) is not None:
        return "ERR DUP"
    if playlist_total(store) >= MAX_PLAYLISTS:
        return "ERR FULL"
    pool = rank_songs(list(store["songs"].values()), mood, genre)
    if not pool:
        return "ERR EMPTY"
    chosen = [song["id"] for song in pool[:count]]
    playlist = make_playlist(pid, name, mood, genre)
    playlist["tracks"] = chosen
    if not add_playlist(store, playlist):
        return "ERR FULL"
    record(store, {"op": "GEN", "pid": pid})
    return "OK GEN " + pid + " " + str(len(chosen))
