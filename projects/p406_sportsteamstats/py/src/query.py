"""Filtering and range scans over stored games."""

import parser


def by_id(app, gid):
    return app.store.find(gid)


def list_all(app):
    return app.store.all_games()


def filter_team(app, team):
    return app.store.by_team(team)


def filter_min_goals(app, floor):
    rows = []
    for game in app.store.all_games():
        if game.goals >= floor:
            rows.append(game)
    return rows


def filter_range(app, low, high):
    rows = []
    for game in app.store.all_games():
        if game.gid < low or game.gid > high:
            continue
        rows.append(game)
    return rows


def filter_possession(app, floor):
    rows = []
    for game in app.store.all_games():
        if game.possession >= floor:
            rows.append(game)
    return rows


def unique_teams(app):
    return app.store.teams()


def count_matching(app, team, min_goals):
    total = 0
    for game in app.store.all_games():
        if team is not None and game.team != team:
            continue
        if game.goals < min_goals:
            continue
        total += 1
    return total


def total_goals(app, team=None):
    total = 0
    for game in app.store.all_games():
        if team is not None and game.team != team:
            continue
        total += game.goals
    return total


def best_by_goals(app):
    best = None
    for game in app.store.all_games():
        if best is None:
            best = game
            continue
        if game.goals > best.goals:
            best = game
        elif game.goals == best.goals and game.gid < best.gid:
            best = game
    return best


def validate_team_arg(text):
    team = parser.parse_team(text)
    if team is None:
        return None
    return team
