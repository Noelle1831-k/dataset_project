"""Deterministic multi-key ranking and top-K leaderboard extraction."""

import parser
import store

RANK_LIMIT = 100


def rank_key(game):
    """Primary numeric keys descending, identifier ascending as final tie-break."""
    return (-game["score"], -game["matches"], game["moves"], game["id"])


def collect_ranked(store_map, theme):
    pool = []
    for game in store.all_games(store_map):
        if game["theme"] == theme:
            pool.append(game)
    pool.sort(key=rank_key)
    return pool


def clamp_k(text):
    """Return a validated 1..100 top-K width, or -1 when malformed."""
    value = parser.to_int(text)
    if value is None or value < 1 or value > RANK_LIMIT:
        return -1
    return value


def handle_rank(store_map, args):
    if not parser.expect_arity(args, 2, 2):
        return ["ERR ARG_COUNT"]
    theme = args[0].lower()
    if not store.theme_exists(theme):
        return ["ERR THEME"]
    width = clamp_k(args[1])
    if width < 0:
        return ["ERR RANGE"]
    pool = collect_ranked(store_map, theme)
    take = min(width, len(pool))
    lines = ["RANK " + str(take)]
    position = 0
    while position < take:
        game = pool[position]
        lines.append(
            "R "
            + str(position + 1)
            + " "
            + game["id"]
            + " "
            + str(game["score"])
            + " "
            + str(game["matches"])
        )
        position += 1
    return lines
