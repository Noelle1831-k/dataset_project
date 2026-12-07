import copy

CORE_KEYS = ("ship", "tick", "score", "kills", "damage", "entities")
MAX_HISTORY = 64


def capture(state):
    """Detach the mutable core from the live state before a mutation."""
    snapshot = {}
    for key in CORE_KEYS:
        snapshot[key] = copy.deepcopy(state[key])
    return snapshot


def push(state):
    """Record a restore point, dropping the oldest entry at capacity."""
    state["history"].append(capture(state))
    if len(state["history"]) > MAX_HISTORY:
        del state["history"][0]


def undo(state, amount):
    """Restore the state preceding the last amount mutations."""
    if amount < 1 or amount > MAX_HISTORY:
        return "ARG"
    depth_now = depth(state)
    if amount > depth_now:
        return "HISTORY"
    snapshot = state["history"][-amount]
    for key in CORE_KEYS:
        state[key] = copy.deepcopy(snapshot[key])
    keep = depth_now - amount
    del state["history"][keep:]
    return None


def depth(state):
    return len(state["history"])
