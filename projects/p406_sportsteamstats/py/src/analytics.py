"""Aggregate statistics and deterministic report formatting."""

import ranking


def mean_of(total, count):
    if count <= 0:
        return 0
    return total // count


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def collect(app, team=None):
    rows = []
    for game in app.store.all_games():
        if team is not None and game.team != team:
            continue
        rows.append(game)
    return rows


def aggregate(rows):
    count = 0
    goals = 0
    assists = 0
    shots = 0
    poss = 0
    points = 0
    for game in rows:
        count += 1
        goals += game.goals
        assists += game.assists
        shots += game.shots
        poss += game.possession
        points += game.points()
    stats = {
        "games": count,
        "goals": goals,
        "assists": assists,
        "shots": shots,
        "poss": mean_of(poss, count),
        "points": points,
        "median": median_of([game.goals for game in rows]),
    }
    return stats


def best_team(rows):
    if not rows:
        return "-"
    totals = {}
    for game in rows:
        totals[game.team] = totals.get(game.team, 0) + game.points()
    chosen = None
    value = -1
    for name in sorted(totals.keys()):
        if totals[name] > value:
            value = totals[name]
            chosen = name
    return chosen if chosen is not None else "-"


def format_stats(rows, label):
    stats = aggregate(rows)
    games = stats["games"]
    goals = stats["goals"]
    assists = stats["assists"]
    shots = stats["shots"]
    poss = stats["poss"]
    points = stats["points"]
    median = stats["median"]
    team = best_team(rows)
    scope = label if label is not None else "*"
    return ("STATS scope=%s games=%d goals=%d assists=%d shots=%d poss=%d "
            "points=%d median=%d best=%s" %
            (scope, games, goals, assists, shots, poss, points, median, team))


def format_rank(pos, game):
    return "RANK %d %d %s %d %d" % (
        pos, game.gid, game.team, game.goals, game.points())


def format_game(game):
    return "GAME %d %s %d %d %d %d %d" % (
        game.gid, game.team, game.goals, game.assists,
        game.shots, game.possession, game.points())


def improvement(rows):
    """Compare the last two games of a team; returns signed goal delta."""
    if len(rows) < 2:
        return 0
    recent = rows[-1]
    prior = rows[-2]
    return recent.goals - prior.goals


def report_lines(app, team=None):
    rows = collect(app, team)
    stats = aggregate(rows)
    lines = [format_stats(rows, team)]
    lines.append("REPORT games=%d points=%d leader=%s" %
                 (stats["games"], stats["points"], ranking.leader(app)))
    return lines
