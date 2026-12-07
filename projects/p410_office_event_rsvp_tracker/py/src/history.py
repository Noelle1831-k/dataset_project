"""Undo journal: record mutations and replay their inverse."""

from parser import exact_arity, parse_int
from store import MAX_ACTIONS, find_event, find_guest, remove_event, remove_guest


def push(state, action):
    log = state["actions"]
    if len(log) >= MAX_ACTIONS:
        del log[0]
    log.append(action)
    return len(log)


def apply_inverse(state, action):
    kind = action["kind"]
    eid = action["eid"]
    event = find_event(state, eid)
    if kind == "EVENT":
        return remove_event(state, eid)
    if event is None:
        return False
    if kind == "INVITE":
        return remove_guest(event, action["guest"])
    if kind == "RSVP":
        guest = find_guest(event, action["guest"])
        if guest is None:
            return False
        guest["status"] = action["prev_status"]
        guest["party"] = action["prev_party"]
        guest["ts"] = action["prev_ts"]
        return True
    return False


def undo(state, count):
    done = 0
    while done < count and state["actions"]:
        action = state["actions"].pop()
        apply_inverse(state, action)
        done += 1
    return done


def handle_undo(state, parts):
    if not exact_arity(parts, 2):
        return "ERR ARITY"
    count = parse_int(parts[1], 1, 50)
    if count is None:
        return "ERR BAD_COUNT"
    done = undo(state, count)
    return "OK UNDO %d" % done
