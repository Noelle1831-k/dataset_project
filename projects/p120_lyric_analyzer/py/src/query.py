"""Filtered line listing and predicate matching."""

from parser import normalize_token, valid_id
from store import MAX_LINES


def matches(text, keyword):
    if keyword is None:
        return True
    return keyword in text


def show(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARGS"]
    song_id = args[0]
    if not valid_id(song_id):
        return ["ERR ID"]
    song = store.find(song_id)
    if song is None:
        return ["ERR NO_SONG"]
    keyword = None
    if len(args) == 2:
        keyword = normalize_token(args[1])
        if not keyword:
            return ["ERR TEXT"]
    lines = ["SONG " + song.song_id + " " + song.genre + " " + str(len(song.lines))]
    shown = 0
    index = 0
    while index < len(song.lines):
        text = song.lines[index]
        if matches(text, keyword):
            lines.append("LINE " + str(index + 1) + " " + text)
            shown += 1
        index += 1
    lines.append("END " + str(shown) + " " + str(len(song.lines)))
    return lines
