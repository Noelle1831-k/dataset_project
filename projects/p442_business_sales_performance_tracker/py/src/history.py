"""Undoable action stack with inverse-state replay."""

import store

MAX_HISTORY = 512


def record(ledger, kind, key, before):
    """Push one undoable action; the oldest entry is evicted when full."""
    entry = {
        "seq": store.next_seq(ledger),
        "kind": kind,
        "key": key,
        "before": before,
    }
    stack = ledger["history"]
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(entry)
    return entry["seq"]


def undo_last(ledger):
    """Revert the newest action and return (kind, key), or None if empty."""
    stack = ledger["history"]
    if len(stack) == 0:
        return None
    entry = stack.pop()
    kind = entry["kind"]
    key = entry["key"]
    before = entry["before"]
    if kind == "ADD":
        store.erase_sale(ledger, key)
    elif kind == "UPDATE":
        rec = store.lookup(ledger, key)
        if rec is not None and before is not None:
            rec["amount"] = before["amount"]
            rec["units"] = before["units"]
    elif kind == "DEL":
        if before is not None:
            store.insert_sale(ledger, dict(before))
    elif kind == "GOAL":
        if before is None:
            store.drop_goal(ledger, key)
        else:
            store.set_goal(ledger, key, before["target"])
    return (kind, key)


def recent(ledger, limit):
    """Newest-first view of up to limit pending undo entries."""
    stack = ledger["history"]
    if limit > len(stack):
        limit = len(stack)
    rows = []
    idx = len(stack) - 1
    while len(rows) < limit and idx >= 0:
        entry = stack[idx]
        rows.append((entry["seq"], entry["kind"], entry["key"]))
        idx -= 1
    return rows


def depth(ledger):
    """Number of currently undoable actions."""
    return len(ledger["history"])
