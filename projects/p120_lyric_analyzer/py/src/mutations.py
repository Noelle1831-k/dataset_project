"""State-changing commands and their invariant checks."""

from parser import normalize_token, normalize_words, join_words, valid_id, positive_int
from store import MAX_LINES, MAX_TEXT, MAX_GENRE


def create(store, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    song_id, raw_genre = args
    if not valid_id(song_id):
        return "ERR ID"
    genre = normalize_token(raw_genre)
    if not genre:
        return "ERR ARGS"
    if len(genre) > MAX_GENRE:
        return "ERR LIMIT"
    if store.find(song_id) is not None:
        return "ERR EXISTS"
    song = store.create(song_id, genre)
    if song is None:
        return "ERR LIMIT"
    history.record("CREATE", song_id)
    return "OK CREATE " + song_id + " " + genre


def add(store, history, args):
    if len(args) < 2:
        return "ERR ARGS"
    song_id = args[0]
    if not valid_id(song_id):
        return "ERR ID"
    song = store.find(song_id)
    if song is None:
        return "ERR NO_SONG"
    words = normalize_words(args[1:])
    if not words:
        return "ERR TEXT"
    text = join_words(words)
    if len(text) > MAX_TEXT or len(song.lines) >= MAX_LINES:
        return "ERR LIMIT"
    number = store.add_line(song, text)
    history.record("ADD", song_id)
    return "OK ADD " + song_id + " " + str(number) + " " + str(len(words))


def set_line(store, history, args):
    if len(args) < 3:
        return "ERR ARGS"
    song_id = args[0]
    if not valid_id(song_id):
        return "ERR ID"
    song = store.find(song_id)
    if song is None:
        return "ERR NO_SONG"
    number = positive_int(args[1])
    if number is None or number > len(song.lines):
        return "ERR LINE"
    words = normalize_words(args[2:])
    if not words:
        return "ERR TEXT"
    text = join_words(words)
    if len(text) > MAX_TEXT:
        return "ERR LIMIT"
    index = number - 1
    old_text = song.lines[index]
    store.set_line(song, index, text)
    history.record("SET", song_id, index, old_text)
    return "OK SET " + song_id + " " + str(number) + " " + str(len(words))


def delete(store, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    song_id = args[0]
    if not valid_id(song_id):
        return "ERR ID"
    song = store.find(song_id)
    if song is None:
        return "ERR NO_SONG"
    number = positive_int(args[1])
    if number is None or number > len(song.lines):
        return "ERR LINE"
    index = number - 1
    old_text = store.delete_line(song, index)
    history.record("DEL", song_id, index, old_text)
    remaining = len(song.lines)
    return "OK DEL " + song_id + " " + str(number) + " " + str(remaining)
