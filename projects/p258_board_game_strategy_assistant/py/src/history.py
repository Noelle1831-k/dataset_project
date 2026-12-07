def capture(state, action):
    players = {}
    for pid, player in state.players.items():
        players[pid] = player.clone()
    return {
        "action": action,
        "initialized": state.initialized,
        "target": state.target,
        "players": players,
    }


def push(history, snapshot):
    history.append(snapshot)


def restore(state, snapshot):
    state.initialized = snapshot["initialized"]
    state.target = snapshot["target"]
    state.players = snapshot["players"]


def undo(history, state):
    if len(history) == 0:
        return None
    snapshot = history.pop()
    restore(state, snapshot)
    return snapshot["action"]


def clear(history):
    history.clear()


def depth(history):
    return len(history)


def last_action(history):
    if len(history) == 0:
        return "NONE"
    return history[-1]["action"]
