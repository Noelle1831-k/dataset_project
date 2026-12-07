"""Predicate filtering and candidate scans over the live entry set."""

import store


def filter_by_sport(tracker, sport):
    """Collect every entry belonging to one sport."""
    out = []
    for entry in tracker.scan():
        if entry.sport == sport:
            out.append(entry)
    return out


def filter_by_game(tracker, sport, game):
    """Collect entries matching both sport and game."""
    out = []
    for entry in tracker.scan():
        if entry.sport != sport:
            continue
        if entry.game != game:
            continue
        out.append(entry)
    return out


def filter_by_score(tracker, sport, floor_score):
    """Collect entries at or above a score floor."""
    out = []
    for entry in tracker.scan():
        if entry.sport == sport and entry.score >= floor_score:
            out.append(entry)
    return out


def select_game(tracker, sport, game):
    """Dispatch to the narrowest matching scan."""
    if game is None:
        return filter_by_sport(tracker, sport)
    return filter_by_game(tracker, sport, game)


def count_by_sport(tracker, sport):
    return len(filter_by_sport(tracker, sport))


def distinct_games(tracker, sport):
    """Sorted unique game names for a sport."""
    games = {}
    for entry in tracker.scan():
        if entry.sport == sport:
            games[entry.game] = True
    return sorted(games.keys())
