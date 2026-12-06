"""Aggregate statistics and stable report rendering."""

import ranking
import store


def player_army(app):
    """Four unit counts of the player kingdom."""
    player = app.kingdoms[0]
    values = []
    for index in range(4):
        values.append(player.army[index])
    return values


def score_board(app):
    """Sorted score vector across all six kingdoms."""
    values = []
    for kingdom in app.kingdoms:
        values.append(ranking.score(kingdom))
    values.sort()
    return values


def summary(app):
    """Mean, median, maximum and minimum score."""
    values = score_board(app)
    total = 0
    for value in values:
        total += value
    count = len(values)
    mean = total // count
    median = (values[2] + values[3]) // 2
    return (mean, median, values[-1], values[0])


def stats_lines(app):
    """Render the two-line STATS report."""
    army = player_army(app)
    total = 0
    for value in army:
        total += value
    mean, median, high, low = summary(app)
    first = "STATS ARMY %d %d %d %d %d" % (army[0], army[1], army[2], army[3], total)
    second = "STATS SCORE %d %d %d %d" % (mean, median, high, low)
    return [first, second]


def economy_line(app):
    """Compact resource snapshot used by diagnostic callers."""
    player = app.kingdoms[0]
    total = store.resource_total(player)
    return "ECONOMY %d %d %d %d %d" % (player.gold, player.food, player.wood,
                                      player.stone, total)
