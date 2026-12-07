"""Mission state, target containers and lookup helpers."""

MAX_TARGETS = 64
MAX_HISTORY = 128
ACTIVE = 0
NEUTRALIZED = 1


def create_state():
    """Create an uninitialized mission dictionary with stable field names."""
    return {
        "initialized": False, "wind": 0, "visibility": 100,
        "ammo": 10, "alert": 0, "score": 0, "shots": 0, "hits": 0,
        "failed": 0, "targets": [],
    }


def reset_state(state):
    """Clear a dictionary in place so callers keep sharing the same object."""
    state.clear()
    state.update(create_state())


def clone_state(state):
    """Create a deep, history-safe copy without importing general utilities."""
    copy = dict(state)
    copy["targets"] = [dict(target) for target in state["targets"]]
    return copy


def find_target(state, target_id):
    """Return the target index or -1 when no exact identifier exists."""
    for index in range(len(state["targets"])):
        if state["targets"][index]["id"] == target_id:
            return index
    return -1


def add_target(state, target_id, priority, distance, value):
    """Append a target, returning its index or -1 when the container is full."""
    if len(state["targets"]) >= MAX_TARGETS:
        return -1
    state["targets"].append({
        "id": target_id, "priority": priority, "distance": distance,
        "value": value, "status": ACTIVE,
    })
    return len(state["targets"]) - 1


def active_count(state):
    """Count targets still available for a shot."""
    total = 0
    for target in state["targets"]:
        if target["status"] == ACTIVE:
            total += 1
    return total


def neutralized_count(state):
    """Count targets already removed from the mission board."""
    total = 0
    for target in state["targets"]:
        if target["status"] == NEUTRALIZED:
            total += 1
    return total


def value_total(state):
    """Sum declared values across every target."""
    total = 0
    for target in state["targets"]:
        total += target["value"]
    return total


def active_value(state):
    """Sum values belonging only to active targets."""
    total = 0
    for target in state["targets"]:
        if target["status"] == ACTIVE:
            total += target["value"]
    return total
