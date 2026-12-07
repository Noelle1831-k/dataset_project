"""Roster container, capacity checks and immutable snapshots."""

DEFAULT_CAPACITY = 1000


def new_player(pid, name, skill, form, exp, strategy):
    record = {
        "pid": pid,
        "name": name,
        "skill": skill,
        "form": form,
        "exp": exp,
        "strategy": strategy,
        "games": 0,
        "residual": 0,
        "actual_sum": 0,
    }
    return record


def new_store():
    return {"capacity": 0, "initialized": False, "players": []}


def reset_store(store, capacity):
    store["capacity"] = capacity
    store["initialized"] = True
    store["players"] = []
    return store


def find_index(store, pid):
    index = 0
    players = store["players"]
    while index < len(players):
        if players[index]["pid"] == pid:
            return index
        index += 1
    return -1


def find_player(store, pid):
    index = find_index(store, pid)
    if index < 0:
        return None
    return store["players"][index]


def has_player(store, pid):
    return find_index(store, pid) >= 0


def ensure_capacity(store):
    return len(store["players"]) < store["capacity"]


def player_snapshot(player):
    return dict(player)


def restore_player(store, index, snapshot):
    store["players"][index] = dict(snapshot)


def remove_player(store, pid):
    index = find_index(store, pid)
    if index < 0:
        return False
    del store["players"][index]
    return True


def total_games(store):
    total = 0
    for player in store["players"]:
        total += player["games"]
    return total


def total_actual(store):
    total = 0
    for player in store["players"]:
        total += player["actual_sum"]
    return total


def player_count(store):
    return len(store["players"])
