"""Undo stack built from whole-state snapshots."""
import copy

MAX_HISTORY = 32
_history = []


def clear_history():
    """Discard snapshots, normally because a new INIT arrived."""
    _history.clear()


def push_history(state, label):
    """Capture the state before a successful mutation."""
    if len(_history) >= MAX_HISTORY:
        _history.pop(0)
    _history.append({"state": copy.deepcopy(state), "label": label})


def undo(state):
    """Restore the newest snapshot or report that none exists."""
    del state
    if not _history:
        return None
    entry = _history.pop()
    return entry["state"], "OK UNDO " + entry["label"]


def history_size():
    """Expose stack depth for invariant checks and diagnostics."""
    return len(_history)
