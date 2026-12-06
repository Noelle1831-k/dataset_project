"""Bounded undo stack holding pre-mutation state snapshots."""
from store import MAX_HISTORY


def make_history():
    return []


def trim(hist):
    """Drop the oldest snapshots beyond the configured depth."""
    overflow = len(hist) - MAX_HISTORY
    while overflow > 0:
        hist.pop(0)
        overflow -= 1
    return len(hist)


def record(hist, label, snap):
    """Push a pre-mutation snapshot and return the new stack depth."""
    hist.append((label, snap))
    return trim(hist)


def undo(hist, state):
    """Restore the newest snapshot; report the command that was reverted."""
    if not hist:
        return False, ["ERR NO_UNDO"], state
    label, snap = hist.pop()
    lines = ["OK UNDO " + label, "STATE events=%d players=%d games=%d" % (
        len(snap.events), len(snap.players), len(snap.games))]
    return True, lines, snap


def depth(hist):
    return len(hist)


def peek_label(hist):
    if not hist:
        return "-"
    return hist[-1][0]
