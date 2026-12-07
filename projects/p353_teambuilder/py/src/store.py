"""Core containers and roster indexing for the TeamBuilder engine."""

from parser import ROLES

CAPACITY = 32
MAX_BUDGET = 1000000


def make_state():
    """Create an empty, fully initialised engine state."""
    return {
        "budget": 0,
        "tick": 0,
        "roster": [],
        "matches": [],
        "log": [],
        "history": [],
    }


def reset_state(state, budget):
    """Full reset used by INIT; undo history is deliberately dropped."""
    state["budget"] = budget
    state["tick"] = 0
    state["roster"] = []
    state["matches"] = []
    state["log"] = []
    state["history"] = []
    return state


def make_athlete(aid, name, role, cost, skill):
    """Build one athlete record with all counters zeroed."""
    return {
        "id": aid,
        "name": name,
        "role": role,
        "cost": cost,
        "skill": skill,
        "matches": 0,
    }


def find_athlete(state, aid):
    """Linear id lookup over the roster, None when absent."""
    for athlete in state["roster"]:
        if athlete["id"] == aid:
            return athlete
    return None


def add_athlete(state, athlete):
    """Append only when capacity remains; returns True on success."""
    if len(state["roster"]) >= CAPACITY:
        return False
    state["roster"].append(athlete)
    return True


def remove_athlete(state, aid):
    """Remove and return the athlete with `aid`, or None."""
    roster = state["roster"]
    index = 0
    while index < len(roster):
        if roster[index]["id"] == aid:
            return roster.pop(index)
        index += 1
    return None


def roster_count(state):
    return len(state["roster"])


def total_skill(state):
    total = 0
    for athlete in state["roster"]:
        total += athlete["skill"]
    return total


def total_spent(state):
    spent = 0
    for athlete in state["roster"]:
        spent += athlete["cost"]
    return spent


def clone_roster(state):
    """Deep copy of athlete dicts for undo snapshots."""
    copies = []
    for athlete in state["roster"]:
        copies.append(dict(athlete))
    return copies


def clone_matches(state):
    return [tuple(entry) for entry in state["matches"]]


def has_role(state, role):
    return role in ROLES
