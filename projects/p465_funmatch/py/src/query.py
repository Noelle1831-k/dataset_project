"""Filtering, predicate matching and listing queries over the game store."""

import parser
import store

STATUS_VALUES = ("playing", "won", "all")


def list_key(game):
    """Score first, then matches, then stable ascending identifier."""
    return (-game["score"], -game["matches"], game["id"])


def keeps(game, theme, status):
    if theme != "all" and game["theme"] != theme:
        return False
    if status == "all":
        return True
    return game["status"] == status


def handle_list(store_map, args):
    if not parser.expect_arity(args, 0, 2):
        return ["ERR ARG_COUNT"]
    theme = "all"
    status = "all"
    if len(args) >= 1:
        theme = args[0].lower()
        if theme != "all" and not store.theme_exists(theme):
            return ["ERR THEME"]
    if len(args) == 2:
        status = args[1].lower()
        if status not in STATUS_VALUES:
            return ["ERR STATUS"]
    games = []
    for game in store.all_games(store_map):
        if keeps(game, theme, status):
            games.append(game)
    games.sort(key=list_key)
    lines = ["LIST " + str(len(games))]
    for game in games:
        lines.append(
            "G "
            + game["id"]
            + " "
            + game["theme"]
            + " "
            + str(game["score"])
            + " "
            + str(game["matches"])
            + " "
            + game["status"]
        )
    return lines

