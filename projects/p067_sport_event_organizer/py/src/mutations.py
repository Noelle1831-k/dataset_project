import store as store_mod


def add_event(state, event_id, sport, date, location, capacity):
    if state.get(event_id) is not None:
        return "DUP"
    if len(state.events) >= store_mod.MAX_EVENTS:
        return "CAPACITY"
    state.add(event_id, sport, date, location, capacity)
    return None


def register_team(state, event_id, team_id, players):
    event = state.get(event_id)
    if event is None:
        return "NOT_FOUND"
    if event["played"]:
        return "STATE"
    if state.team_index(event, team_id) >= 0:
        return "DUP"
    if len(event["team_ids"]) >= store_mod.MAX_TEAMS:
        return "CAPACITY"
    if event["total_players"] + players > event["capacity"]:
        return "CAPACITY"
    state.add_team(event, team_id, players)
    return None


def assign_referee(state, event_id, referee):
    event = state.get(event_id)
    if event is None:
        return "NOT_FOUND"
    if event["played"]:
        return "STATE"
    if event["referee"] != "":
        return "CONFLICT"
    event["referee"] = referee
    return None


def record_result(state, event_id, home_score, away_score):
    event = state.get(event_id)
    if event is None:
        return "NOT_FOUND"
    if event["played"]:
        return "STATE"
    if len(event["team_ids"]) < 2 or event["referee"] == "":
        return "STATE"
    event["played"] = 1
    event["home_score"] = home_score
    event["away_score"] = away_score
    return None


def remove_event(state, event_id):
    event = state.get(event_id)
    if event is None:
        return "NOT_FOUND", None
    snapshot = dict(event)
    snapshot["team_ids"] = list(event["team_ids"])
    state.remove(event_id)
    return None, snapshot
