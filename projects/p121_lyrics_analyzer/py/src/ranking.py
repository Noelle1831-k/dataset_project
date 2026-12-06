"""Deterministic ranking: frequency top-K and corpus leaderboard."""

from analytics import sentiment, top_words, word_counts
from parser import parse_nonneg, valid_id


def uniqueness_bp(song):
    words = song.words()
    if words == 0:
        return 0
    return len(word_counts(song)) * 10000 // words


def do_top(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    sid, count_text = args
    if not valid_id(sid):
        return ["ERR ID"]
    song = store.get(sid)
    if song is None:
        return ["ERR NOTFOUND"]
    count = parse_nonneg(count_text)
    if count is None or count < 1:
        return ["ERR NUM"]
    rows = []
    position = 1
    for word, freq in top_words(song, count):
        rows.append("TOP %d %s %d" % (position, word, freq))
        position += 1
    return rows


def rank_entries(store):
    entries = []
    for sid in store.ids():
        song = store.get(sid)
        entries.append((sid, sentiment(song), uniqueness_bp(song)))
    entries.sort(key=lambda item: (-item[1], -item[2], item[0]))
    return entries


def do_rank(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    count = parse_nonneg(args[0])
    if count is None or count < 1:
        return ["ERR NUM"]
    entries = rank_entries(store)
    if count < len(entries):
        entries = entries[:count]
    rows = []
    position = 1
    for sid, score, uniq in entries:
        rows.append("RANK %d %s %d %d" % (position, sid, score, uniq))
        position += 1
    return rows
