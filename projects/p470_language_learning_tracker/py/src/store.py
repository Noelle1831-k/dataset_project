GOAL_MAX = 64
SESSION_MAX = 256
WORD_MAX = 128

def new_state():
    return {"goals": [], "sessions": [], "words": []}

def clone_state(state):
    return {
        "goals": [dict(g) for g in state["goals"]],
        "sessions": [dict(s) for s in state["sessions"]],
        "words": [dict(w) for w in state["words"]],
    }

def find_goal(state, gid):
    for goal in state["goals"]:
        if goal["id"] == gid:
            return goal
    return None

def find_session(state, sid):
    for session in state["sessions"]:
        if session["id"] == sid:
            return session
    return None

def find_word(state, wid):
    for word in state["words"]:
        if word["id"] == wid:
            return word
    return None

def add_goal(state, gid, target):
    goal = find_goal(state, gid)
    if goal is not None:
        goal["target"] = target
        return True
    if len(state["goals"]) >= GOAL_MAX:
        return False
    state["goals"].append({"id": gid, "target": target})
    return True

def add_session(state, sid, gid, minutes, day):
    if find_session(state, sid) is not None or len(state["sessions"]) >= SESSION_MAX:
        return False
    state["sessions"].append({"id": sid, "gid": gid, "minutes": minutes, "day": day})
    return True

def upsert_word(state, wid, gid, term, mastery):
    word = find_word(state, wid)
    if word is not None:
        word["gid"], word["term"], word["mastery"] = gid, term, mastery
        return True
    if len(state["words"]) >= WORD_MAX:
        return False
    state["words"].append({"id": wid, "gid": gid, "term": term, "mastery": mastery})
    return True
