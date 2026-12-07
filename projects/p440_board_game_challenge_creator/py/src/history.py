"""Undo journal: one inverse action per mutating command."""

import store
from parser import ParseError


def record(state, cid, kind, **details):
    journal = state["history"].setdefault(cid, [])
    action = {"kind": kind}
    action.update(details)
    journal.append(action)


def has_history(state, cid):
    journal = state["history"].get(cid)
    return journal is not None and len(journal) > 0


def undo_last(state, cid):
    if not has_history(state, cid):
        raise ParseError("NO_UNDO")
    journal = state["history"][cid]
    action = journal.pop()
    kind = action["kind"]
    if kind == "CREATE":
        store.remove_challenge(state, cid)
    else:
        challenge = store.find_challenge(state, cid)
        if challenge is None:
            raise ParseError("UNKNOWN_ID")
        if kind == "MISSION":
            store.remove_mission(challenge, action["mid"])
        elif kind == "LIMIT":
            challenge["budget"] = action["old_budget"]
        elif kind == "PLAY":
            store.remove_play(challenge, action["pid"])
        else:
            raise ParseError("BAD_ARGS")
    return kind
