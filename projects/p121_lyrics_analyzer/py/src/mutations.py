"""State transitions: create, append, replace and delete songs."""

from parser import MAX_TITLE, MAX_WORDS, parse_lyrics, valid_id
from store import Song, MAX_SONGS


def _count(lines):
    total = 0
    for line in lines:
        total += len(line)
    return total


def do_load(store, history, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    sid, title, lyrics = args
    if not valid_id(sid):
        return ["ERR ID"]
    if store.has(sid):
        return ["ERR DUP"]
    if len(title) > MAX_TITLE:
        return ["ERR ARGS"]
    lines = parse_lyrics(lyrics)
    if not lines:
        return ["ERR EMPTY"]
    count = _count(lines)
    if count > MAX_WORDS:
        return ["ERR RANGE"]
    if store.size() >= MAX_SONGS:
        return ["ERR RANGE"]
    history.push(store)
    if not store.put(Song(sid, title, lines)):
        history.drop()
        return ["ERR RANGE"]
    return ["OK LOAD %s %d" % (sid, count)]


def do_append(store, history, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    sid, lyrics = args
    if not valid_id(sid):
        return ["ERR ID"]
    song = store.get(sid)
    if song is None:
        return ["ERR NOTFOUND"]
    lines = parse_lyrics(lyrics)
    if not lines:
        return ["ERR EMPTY"]
    added = _count(lines)
    if song.words() + added > MAX_WORDS:
        return ["ERR RANGE"]
    history.push(store)
    for line in lines:
        song.lines.append(list(line))
    return ["OK APPEND %s %d" % (sid, song.words())]


def do_update(store, history, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    sid, title, lyrics = args
    if not valid_id(sid):
        return ["ERR ID"]
    if len(title) > MAX_TITLE:
        return ["ERR ARGS"]
    song = store.get(sid)
    if song is None:
        return ["ERR NOTFOUND"]
    lines = parse_lyrics(lyrics)
    if not lines:
        return ["ERR EMPTY"]
    count = _count(lines)
    if count > MAX_WORDS:
        return ["ERR RANGE"]
    history.push(store)
    song.title = title
    song.lines = [list(line) for line in lines]
    return ["OK UPDATE %s %d" % (sid, count)]


def do_delete(store, history, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    sid = args[0]
    if not valid_id(sid):
        return ["ERR ID"]
    if not store.has(sid):
        return ["ERR NOTFOUND"]
    history.push(store)
    store.remove(sid)
    return ["OK DEL %s" % sid]
