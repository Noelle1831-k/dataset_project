"""Read-only queries: filtered song listing and playlist inspection."""

from parser import int_in, valid_word
from ranking import song_score
from store import get_playlist, get_song


def song_line(song):
    return (
        f"SONG {song['id']} {song['title']} {song['genre']} {song['mood']} "
        f"{song['energy']} {song['dur']} {song['pop']} {song_score(song)}"
    )


def cmd_list(store, args):
    if len(args) != 5:
        return "ERR ARGS"
    genre, mood = args[1], args[2]
    if genre != "any" and not valid_word(genre):
        return "ERR ARGS"
    if mood != "any" and not valid_word(mood):
        return "ERR ARGS"
    low = int_in(args[3], 0, 100)
    high = int_in(args[4], 0, 100)
    if low is None or high is None:
        return "ERR VALUE"
    if low > high:
        return "ERR RANGE"
    matches = []
    for song in store["songs"].values():
        if genre != "any" and song["genre"] != genre:
            continue
        if mood != "any" and song["mood"] != mood:
            continue
        if song["energy"] < low or song["energy"] > high:
            continue
        matches.append(song)
    matches.sort(key=lambda song: song["id"])
    lines = [f"LIST {len(matches)}"]
    for song in matches:
        lines.append(song_line(song))
    lines.append("END")
    return "\n".join(lines)


def cmd_show(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    pid = args[1]
    playlist = get_playlist(store, pid)
    if playlist is None:
        return "ERR NOTFOUND"
    tracks = playlist["tracks"]
    lines = [f"PLAYLIST {playlist['id']} {playlist['name']} {len(tracks)}"]
    rank = 1
    for sid in tracks:
        song = get_song(store, sid)
        if song is None:
            continue
        lines.append(
            f"TRACK {rank} {song['id']} {song['title']} {song['genre']} "
            f"{song['mood']} {song['energy']} {song['dur']} {song['pop']} "
            f"{song_score(song)}"
        )
        rank += 1
    lines.append("END")
    return "\n".join(lines)
