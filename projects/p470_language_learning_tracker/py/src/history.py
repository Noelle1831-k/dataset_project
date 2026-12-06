from store import clone_state

HISTORY_MAX = 200

def restore(state, snapshot):
    state["goals"] = [dict(g) for g in snapshot["goals"]]
    state["sessions"] = [dict(s) for s in snapshot["sessions"]]
    state["words"] = [dict(w) for w in snapshot["words"]]

def remember(history, state, action):
    history.append((clone_state(state), action))
    if len(history) > HISTORY_MAX:
        history.pop(0)

def depth(history):
    return len(history)

def peek_action(history):
    if not history:
        return None
    return history[-1][1]

def undo(history, state):
    if not history:
        return None
    snapshot, action = history.pop()
    restore(state, snapshot)
    return action
