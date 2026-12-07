"""Create, update and delete state transitions with invariant checks."""

import parser
import store
from ranking import composite_of


def add_entry(tracker, tokens):
    """ADD sid sport game score minutes stat -> OK ADD ..."""
    sid = parser.parse_bounded(tokens[1], parser.MIN_ID, parser.MAX_ID)
    sport = parser.parse_word(tokens[2], "ERR SPORT", 12, False)
    game = parser.parse_word(tokens[3], "ERR GAME", 12, True)
    score = parser.parse_bounded(tokens[4], parser.MIN_SCORE, parser.MAX_SCORE)
    minutes = parser.parse_bounded(tokens[5], parser.MIN_MINUTES, parser.MAX_MINUTES)
    stat = parser.parse_bounded(tokens[6], parser.MIN_STAT, parser.MAX_STAT)

    if tracker.get(sid) is not None:
        raise parser.CommandError("ERR DUP")
    if tracker.is_full():
        raise parser.CommandError("ERR FULL")

    entry = store.Entry(sid, sport, game, score, minutes, stat, tracker.next_seq())
    tracker.put(entry)
    store.push_history(tracker, {"kind": "ADD", "sid": sid, "old": None, "snap": None})
    return "OK ADD %d %d" % (sid, composite_of(entry))


def update_entry(tracker, tokens):
    """UPD sid score minutes stat -> OK UPD ..."""
    sid = parser.parse_bounded(tokens[1], parser.MIN_ID, parser.MAX_ID)
    score = parser.parse_bounded(tokens[2], parser.MIN_SCORE, parser.MAX_SCORE)
    minutes = parser.parse_bounded(tokens[3], parser.MIN_MINUTES, parser.MAX_MINUTES)
    stat = parser.parse_bounded(tokens[4], parser.MIN_STAT, parser.MAX_STAT)

    entry = tracker.get(sid)
    if entry is None:
        raise parser.CommandError("ERR NOTFOUND")

    old = entry.copy()
    entry.score = score
    entry.minutes = minutes
    entry.stat = stat
    store.push_history(tracker, {"kind": "UPD", "sid": sid, "old": old, "snap": None})
    return "OK UPD %d %d" % (sid, composite_of(entry))


def delete_entry(tracker, tokens):
    """DEL sid -> OK DEL ..."""
    sid = parser.parse_bounded(tokens[1], parser.MIN_ID, parser.MAX_ID)
    entry = tracker.get(sid)
    if entry is None:
        raise parser.CommandError("ERR NOTFOUND")
    tracker.drop(sid)
    store.push_history(tracker, {"kind": "DEL", "sid": sid,
                                  "old": entry.copy(), "snap": None})
    return "OK DEL %d" % sid


def reset_all(tracker):
    """INIT: snapshot the whole store so a single UNDO can restore it."""
    snap = tracker.snapshot()
    tracker.clear()
    store.push_history(tracker, {"kind": "INIT", "sid": 0, "old": None, "snap": snap})
    return "OK INIT"
