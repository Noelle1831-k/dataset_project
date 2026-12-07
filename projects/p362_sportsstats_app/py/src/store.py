"""Entity containers, indexing and cap checks for the SportsStats engine."""

MAX_PLAYERS = 100
MAX_RECORDS = 40


def new_store():
    """Fresh empty store; player ids map to player dictionaries."""
    return {"players": {}}


def find_player(store, pid):
    return store["players"].get(pid)


def add_error(store, pid):
    """Pre-flight validation so callers can snapshot before mutating."""
    if pid in store["players"]:
        return "ERR DUP_ID"
    if len(store["players"]) >= MAX_PLAYERS:
        return "ERR CAPACITY"
    return None


def add_player(store, pid, name, team, role):
    store["players"][pid] = {
        "id": pid,
        "name": name,
        "team": team,
        "role": role,
        "recs": {},
    }
    return store["players"][pid]


def remove_player(store, pid):
    return store["players"].pop(pid, None)


def record_error(store, pid, mid):
    player = store["players"].get(pid)
    if player is None:
        return "ERR NO_ID"
    if mid not in player["recs"] and len(player["recs"]) >= MAX_RECORDS:
        return "ERR CAPACITY"
    return None


def put_record(store, pid, mid, points, minutes, assists):
    """Insert or replace one match line for the given player."""
    player = store["players"][pid]
    player["recs"][mid] = {
        "match": mid,
        "points": points,
        "minutes": minutes,
        "assists": assists,
    }


def player_ids(store, team=None):
    """Collect matching ids in ascending numeric order."""
    ids = []
    for pid, player in store["players"].items():
        if team is not None and player["team"] != team:
            continue
        ids.append(pid)
    ids.sort()
    return ids
