"""Roster filters, inclusive skill range scans and line rendering."""

from store import find_player


def parse_range(tokens):
    if len(tokens) != 2:
        return None
    low = tokens[0]
    high = tokens[1]
    if low < 0 or high < 0 or low > 1000 or high > 1000:
        return None
    if low > high:
        return None
    return (low, high)


def sort_by_pid(players):
    return sorted(players, key=lambda item: item["pid"])


def matches_skill(player, low, high):
    return low <= player["skill"] <= high


def filter_by_skill(store, low, high):
    hits = []
    for player in store["players"]:
        if matches_skill(player, low, high):
            hits.append(player)
    return sort_by_pid(hits)


def find_players(store, low, high):
    return filter_by_skill(store, low, high)


def query_player(store, pid):
    return find_player(store, pid)


def format_player_line(player):
    return "PLAYER {} {} {} {} {} {} {}".format(
        player["pid"],
        player["name"],
        player["skill"],
        player["form"],
        player["exp"],
        player["strategy"],
        player["games"],
    )


def render_matches(players):
    lines = []
    for player in players:
        lines.append(format_player_line(player))
    lines.append("FIND count={}".format(len(players)))
    return lines
