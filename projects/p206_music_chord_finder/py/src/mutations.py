"""State transitions for song creation, chord append, and chord deletion."""

import history
from parser import in_range, is_identifier, parse_int, quality_index
from store import (MAX_CHORDS, MAX_SONGS, append_chord, create_song, find_song,
                   find_position, remove_chord, song_count)


def cmd_song(store, args):
    if len(args) != 3:
        return "ERR ARGS"
    song_id, key_token, tempo_token = args
    if not is_identifier(song_id):
        return "ERR ID"
    key = parse_int(key_token)
    tempo = parse_int(tempo_token)
    if key is None or tempo is None:
        return "ERR TYPE"
    if not in_range(key, 0, 11):
        return "ERR KEY"
    if not in_range(tempo, 40, 240):
        return "ERR TEMPO"
    if find_song(store, song_id) is not None:
        return "ERR DUP_ID"
    if song_count(store) >= MAX_SONGS:
        return "ERR CAPACITY"
    store["songs"].append(create_song(song_id, key, tempo))
    history.record_song(store, song_id)
    return "OK SONG " + song_id


def cmd_add(store, args):
    if len(args) != 4:
        return "ERR ARGS"
    song_id, root_token, quality, beats_token = args
    if not is_identifier(song_id):
        return "ERR ID"
    root = parse_int(root_token)
    beats = parse_int(beats_token)
    if root is None or beats is None:
        return "ERR TYPE"
    if not in_range(root, 0, 11):
        return "ERR ROOT"
    if quality_index(quality) < 0:
        return "ERR QUALITY"
    if not in_range(beats, 1, 8):
        return "ERR BEATS"
    song = find_song(store, song_id)
    if song is None:
        return "ERR NO_SONG"
    if len(song["chords"]) >= MAX_CHORDS:
        return "ERR CAPACITY"
    position, start = append_chord(song, root, quality, beats)
    history.record_add(store, song_id)
    return "OK ADD {} {} {}".format(song_id, position, start)


def cmd_del(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    song_id, position_token = args
    if not is_identifier(song_id):
        return "ERR ID"
    position = parse_int(position_token)
    if position is None:
        return "ERR TYPE"
    song = find_song(store, song_id)
    if song is None:
        return "ERR NO_SONG"
    chord = find_position(song, position)
    if chord is None:
        return "ERR INDEX"
    removed = remove_chord(song, position)
    history.record_del(store, song_id, position, removed)
    return "OK DEL {} {} {} {} {}".format(
        song_id, position, removed["root"], removed["quality"], removed["beats"]
    )
