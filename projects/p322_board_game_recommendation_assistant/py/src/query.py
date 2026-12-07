"""Filtering, predicate matching and range scans for discovery."""

import parser

S_THEME = 1
S_PLAYERS = 2
S_CXMAX = 3
S_DURMAX = 4
S_RATINGMIN = 5

SEARCH_BY_TOKEN = {
    "theme": S_THEME,
    "players": S_PLAYERS,
    "cxmax": S_CXMAX,
    "durmax": S_DURMAX,
    "ratingmin": S_RATINGMIN,
}


def matches(game, mode, needle, bound):
    """Evaluate one discovery predicate against a record."""
    if mode == S_THEME:
        return game["theme"] == needle
    if mode == S_PLAYERS:
        return game["minp"] <= bound <= game["maxp"]
    if mode == S_CXMAX:
        return game["cx"] <= bound
    if mode == S_DURMAX:
        return game["dur"] <= bound
    if mode == S_RATINGMIN:
        return game["rating"] >= bound
    return False


def sort_key(item):
    """Ranking: rating descending, identifier ascending."""
    return (-item["rating"], item["id"])


def format_row(game):
    """Single tab-free discovery row."""
    return "{} {} {} {} {}".format(
        game["id"], game["name"], game["rating"], game["cx"], game["dur"]
    )


def cmd_search(store, tokens):
    """SEARCH <field> <value>."""
    if len(tokens) != 3:
        return ["ERR BAD_ARGS"]
    mode = SEARCH_BY_TOKEN.get(tokens[1], 0)
    if mode == 0:
        return ["ERR BAD_FIELD"]
    needle = tokens[2]
    bound = 0
    if mode == S_THEME:
        if not parser.is_word(needle, parser.MAX_THEME_LEN):
            return ["ERR BAD_VALUE"]
    else:
        value = parser.parse_int(needle)
        if value is None:
            return ["ERR BAD_VALUE"]
        bound = value
    hits = []
    for game in store["games"]:
        if matches(game, mode, needle, bound):
            hits.append(game)
    hits.sort(key=sort_key)
    lines = ["SEARCH " + str(len(hits))]
    for game in hits:
        lines.append(format_row(game))
    return lines
