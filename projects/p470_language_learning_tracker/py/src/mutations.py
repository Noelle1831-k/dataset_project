from store import GOAL_MAX, add_goal, add_session, find_goal, find_session, find_word, upsert_word
from history import remember

def set_goal(state, history, gid, target):
    if find_goal(state, gid) is None and len(state["goals"]) >= GOAL_MAX:
        return "FULL"
    remember(history, state, "GOAL")
    add_goal(state, gid, target)
    return None

def create_session(state, history, sid, gid, minutes, day):
    if find_session(state, sid) is not None:
        return "DUP_ID"
    remember(history, state, "SESSION")
    if not add_session(state, sid, gid, minutes, day):
        history.pop()
        return "FULL"
    return None

def put_word(state, history, wid, gid, term, mastery):
    if find_word(state, wid) is None and len(state["words"]) >= 128:
        return "FULL"
    remember(history, state, "WORD")
    if not upsert_word(state, wid, gid, term, mastery):
        history.pop()
        return "FULL"
    return None

def remove_goal(state, history, gid):
    goal = find_goal(state, gid)
    if goal is None:
        return "NO_GOAL"
    remember(history, state, "DROP_G")
    state["goals"] = [g for g in state["goals"] if g["id"] != gid]
    state["sessions"] = [s for s in state["sessions"] if s["gid"] != gid]
    state["words"] = [w for w in state["words"] if w["gid"] != gid]
    return None

def remove_session(state, history, sid):
    if find_session(state, sid) is None:
        return "NO_SESSION"
    remember(history, state, "DROP_S")
    state["sessions"] = [s for s in state["sessions"] if s["id"] != sid]
    return None

def remove_word(state, history, wid):
    if find_word(state, wid) is None:
        return "NO_WORD"
    remember(history, state, "DROP_W")
    state["words"] = [w for w in state["words"] if w["id"] != wid]
    return None
