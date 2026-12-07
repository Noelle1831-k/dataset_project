"""Undo stack with batch snapshots and the replayable action log."""

import parser
import store


def push_snapshot(st, label, detail):
    """Record the pre-mutation state before a batch is applied."""
    entry = {"snap": store.clone_state(st), "label": label, "detail": detail}
    st["history"].append(entry)
    while len(st["history"]) > store.MAX_HISTORY:
        st["history"].pop(0)


def record_action(st, label, detail):
    """Append one ordered action-log entry."""
    st["action_seq"] += 1
    st["actions"].append({
        "seq": st["action_seq"],
        "label": label,
        "detail": detail,
    })


def run_undo(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) != 1:
        return parser.fail("E_ARGS")
    if len(st["history"]) == 0:
        return parser.fail("E_EMPTY")
    entry = st["history"].pop()
    store.restore_state(st, entry["snap"])
    st["undos"] += 1
    record_action(st, "UNDO", entry["label"])
    return "OK UNDO action=%s rolls=%d" % (entry["label"], len(st["rolls"]))
