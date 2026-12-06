"""Range filtering and corpus listing queries."""

from analytics import sentiment
from parser import parse_nonneg


def select_range(store, low, high):
    """Songs with low <= words <= high, ordered words desc then id asc."""
    picked = []
    for sid in store.ids():
        song = store.get(sid)
        words = song.words()
        if words >= low and words <= high:
            picked.append(song)
    picked.sort(key=lambda song: (-song.words(), song.sid))
    return picked


def do_list(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    low = parse_nonneg(args[0])
    high = parse_nonneg(args[1])
    if low is None or high is None:
        return ["ERR NUM"]
    if low > high:
        return ["ERR RANGE"]
    rows = []
    for song in select_range(store, low, high):
        rows.append("LIST %s %d %d" % (song.sid, song.words(), sentiment(song)))
    if not rows:
        return ["LIST EMPTY"]
    return rows
