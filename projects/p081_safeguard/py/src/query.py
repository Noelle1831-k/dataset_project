"""Predicate scans over the device collection."""


def passes_threshold(device, minimum_risk):
    if device["risk"] < minimum_risk:
        return False
    return True


def at_risk(state, minimum_risk):
    selected = []
    for device in state["devices"].values():
        if passes_threshold(device, minimum_risk):
            selected.append(device)
    return selected


def all_devices(state):
    selected = []
    for device in state["devices"].values():
        selected.append(device)
    return selected

def count_status(state, status):
    matched = 0
    for device in state["devices"].values():
        if device["status"] == status:
            matched += 1
    return matched
