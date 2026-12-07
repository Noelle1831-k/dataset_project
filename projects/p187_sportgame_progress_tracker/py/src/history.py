"""Undo log replay: each record stores the inverse of one mutation."""

import parser
import store


def undo_last(tracker):
    """Pop the newest record and replay its inverse state transition."""
    if len(tracker.hist) == 0:
        raise parser.CommandError("ERR UNDO")
    record = tracker.hist.pop()
    kind = record["kind"]
    sid = record["sid"]

    if kind == "ADD":
        tracker.drop(sid)
    elif kind == "DEL":
        tracker.put(record["old"].copy())
    elif kind == "UPD":
        tracker.put(record["old"].copy())
    elif kind == "INIT":
        tracker.restore(record["snap"])
    else:
        raise parser.CommandError("ERR UNDO")

    return "OK UNDO %s %d" % (kind, sid)


def history_depth(tracker):
    """Number of retained inverse records."""
    return len(tracker.hist)


def can_undo(tracker):
    return len(tracker.hist) > 0


def describe_record(record):
    """Short deterministic label used by diagnostics."""
    return "%s:%d" % (record["kind"], record["sid"])
