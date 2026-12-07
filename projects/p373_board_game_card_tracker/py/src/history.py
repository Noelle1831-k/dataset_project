"""Bounded mutation history and inverse-state replay."""

from store import MAX_HISTORY, delete_card, put_card


def push_history(state, kind, card, had_before):
    entries = state["history"]
    if len(entries) >= MAX_HISTORY:
        entries.pop(0)
    entries.append({
        "kind": kind,
        "id": card.id,
        "card": card.clone(),
        "had": had_before,
    })


def clear_history(state):
    state["history"] = []


def undo_last(state):
    entries = state["history"]
    if not entries:
        return None
    entry = entries.pop()
    kind = entry["kind"]
    cid = entry["id"]
    if kind == "ADD":
        delete_card(state, cid)
    else:
        put_card(state, entry["card"].clone())
    return kind, cid


def history_depth(state):
    return len(state["history"])
