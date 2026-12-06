"""Aggregate statistics, integer accuracy ratios and report formatting."""

import parser
import store


def accuracy_bp(matches, moves):
    """Accuracy in basis points using floor division on non-negative values."""
    if moves <= 0:
        return 0
    return (matches * 10000) // moves


def pairs_left(game):
    return game["count"] // 2 - game["matches"]


def stats_line(game):
    return (
        "STATS "
        + game["id"]
        + " "
        + game["status"]
        + " "
        + str(game["moves"])
        + " "
        + str(game["matches"])
        + " "
        + str(pairs_left(game))
        + " "
        + str(game["score"])
        + " "
        + str(accuracy_bp(game["matches"], game["moves"]))
        + " "
        + str(game["streak"])
        + " "
        + str(game["best"])
    )


def median_score(games):
    """Integer median; even-sized samples average the two middle values."""
    values = []
    for game in games:
        values.append(game["score"])
    if len(values) == 0:
        return 0
    values.sort()
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def total_line(store_map):
    games = store.all_games(store_map)
    playing = 0
    won = 0
    total = 0
    best = 0
    for game in games:
        if game["status"] == "won":
            won += 1
        else:
            playing += 1
        total += game["score"]
        if game["best"] > best:
            best = game["best"]
    return (
        "STATS ALL "
        + str(len(games))
        + " "
        + str(playing)
        + " "
        + str(won)
        + " "
        + str(total)
        + " "
        + str(median_score(games))
        + " "
        + str(best)
    )


def handle_stats(store_map, args):
    if not parser.expect_arity(args, 1, 1):
        return ["ERR ARG_COUNT"]
    if args[0].upper() == "ALL":
        return [total_line(store_map)]
    game = store.find_game(store_map, args[0])
    if game is None:
        return ["ERR NO_GAME"]
    return [stats_line(game)]
