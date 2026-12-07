"""Match state container: teams, event log, clock and derived tallies."""

HOME = 0
AWAY = 1


def new_state():
    return {
        "active": False,
        "home": "",
        "away": "",
        "period": 0,
        "seq": 0,
        "tick": 0,
        "undone": 0,
        "events": [],
    }


def activate(state, home, away, period):
    state["active"] = True
    state["home"] = home
    state["away"] = away
    state["period"] = period
    state["seq"] = 0
    state["tick"] = 0
    state["undone"] = 0
    state["events"] = []


def team_name(state, side):
    if side == HOME:
        return state["home"]
    return state["away"]


def side_for_name(state, name):
    """Resolve a team name to a side index, or -1 when unknown."""
    if not state["active"]:
        return -1
    folded = name.upper()
    if folded == state["home"].upper():
        return HOME
    if folded == state["away"].upper():
        return AWAY
    return -1


def rename_team(state, side, name):
    if side == HOME:
        state["home"] = name
    else:
        state["away"] = name


def append_event(state, side, points, tick):
    state["seq"] += 1
    event = {
        "seq": state["seq"],
        "side": side,
        "points": points,
        "tick": tick,
    }
    state["events"].append(event)
    state["tick"] = tick
    return event


def undo_events(state, count):
    """Pop up to count trailing events; returns how many were rolled back."""
    removed = 0
    while removed < count and len(state["events"]) > 0:
        state["events"].pop()
        removed += 1
    state["undone"] += removed
    if len(state["events"]) > 0:
        state["tick"] = state["events"][-1]["tick"]
    else:
        state["tick"] = 0
    return removed


def team_score(state, side):
    total = 0
    for event in state["events"]:
        if event["side"] == side:
            total += event["points"]
    return total


def team_events(state, side):
    count = 0
    for event in state["events"]:
        if event["side"] == side:
            count += 1
    return count


def last_event(state):
    if len(state["events"]) == 0:
        return None
    return state["events"][-1]


def total_points(state):
    total = 0
    for event in state["events"]:
        total += event["points"]
    return total


def score_table(state):
    rows = []
    for side in (HOME, AWAY):
        rows.append([team_name(state, side), team_score(state, side), team_events(state, side)])
    return rows
