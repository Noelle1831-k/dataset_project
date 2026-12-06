"""In-memory song library, playlist registry and capacity limits."""

MAX_SONGS = 512
MAX_PLAYLISTS = 64
MAX_TRACKS = 64
MAX_HISTORY = 128


def new_store():
    return {"songs": {}, "playlists": {}, "history": []}


def make_song(sid, title, genre, mood, energy, dur, pop):
    return {
        "id": sid,
        "title": title,
        "genre": genre,
        "mood": mood,
        "energy": energy,
        "dur": dur,
        "pop": pop,
    }


def make_playlist(pid, name, mood, genre):
    return {
        "id": pid,
        "name": name,
        "mood": mood,
        "genre": genre,
        "tracks": [],
    }


def song_total(store):
    return len(store["songs"])


def playlist_total(store):
    return len(store["playlists"])


def add_song(store, song):
    if len(store["songs"]) >= MAX_SONGS:
        return False
    store["songs"][song["id"]] = song
    return True


def get_song(store, sid):
    return store["songs"].get(sid)


def remove_song(store, sid):
    song = store["songs"].pop(sid, None)
    if song is None:
        return None
    placements = []
    for pid in store["playlists"]:
        playlist = store["playlists"][pid]
        tracks = playlist["tracks"]
        kept = []
        for idx in range(len(tracks)):
            if tracks[idx] == sid:
                placements.append((pid, idx))
            else:
                kept.append(tracks[idx])
        playlist["tracks"] = kept
    return {"song": song, "placements": placements}


def restore_song(store, song, placements):
    store["songs"][song["id"]] = song
    ordered = sorted(placements, key=lambda pair: pair[1])
    for pid, idx in ordered:
        playlist = store["playlists"].get(pid)
        if playlist is None:
            continue
        tracks = playlist["tracks"]
        if idx >= len(tracks):
            tracks.append(song["id"])
        else:
            tracks.insert(idx, song["id"])


def add_playlist(store, playlist):
    if len(store["playlists"]) >= MAX_PLAYLISTS:
        return False
    store["playlists"][playlist["id"]] = playlist
    return True


def get_playlist(store, pid):
    return store["playlists"].get(pid)


def remove_playlist(store, pid):
    return store["playlists"].pop(pid, None)


def set_field(song, field, value):
    song[field] = value
