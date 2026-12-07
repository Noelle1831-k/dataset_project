import store

MAX_HISTORY = 64


def record(state):
    snapshots = state["history"]
    if len(snapshots) >= MAX_HISTORY:
        snapshots.pop(0)
    snapshots.append(store.copy_quests(state["quests"]))


def undo(state):
    snapshots = state["history"]
    if not snapshots:
        return False
    state["quests"] = snapshots.pop()
    return True


def clear(state):
    state["history"].clear()


def available(state):
    return len(state["history"]) > 0


def depth(state):
    return len(state["history"])


def latest_size(state):
    if not state["history"]:
        return 0
    return len(state["history"][-1])
