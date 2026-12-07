"""Deterministic multi-key scoring and top-K recommendation ranking."""

import parser

MIN_LIMIT = 1
MAX_LIMIT = 100
DURATION_WINDOW = 90
COMPLEXITY_WINDOW = 2


def player_points(game, players):
    """Players contribution: full credit only when the range covers the group."""
    if game["minp"] <= players <= game["maxp"]:
        return 300
    return 0


def duration_points(game, wanted):
    """Piecewise closeness credit for playing time."""
    gap = parser.abs_int(game["dur"] - wanted)
    if gap <= 15:
        return 200
    if gap <= 45:
        return 130
    if gap <= 90:
        return 60
    return 0


def complexity_points(game, wanted):
    """Piecewise closeness credit for rules weight."""
    gap = parser.abs_int(game["cx"] - wanted)
    if gap == 0:
        return 150
    if gap == 1:
        return 90
    if gap == 2:
        return 30
    return 0


def theme_points(game, wanted):
    """Theme credit, neutral credit while the preference is open."""
    if wanted == "any":
        return 50
    if game["theme"] == wanted:
        return 100
    return 0


def score_game(game, prefs):
    """Integer score in 0..950."""
    total = 0
    total += player_points(game, prefs["players"])
    total += duration_points(game, prefs["dur"])
    total += complexity_points(game, prefs["cx"])
    total += theme_points(game, prefs["theme"])
    total += game["rating"] * 2
    return total


def eligible(game, prefs):
    """Hard filters applied before scoring."""
    if not (game["minp"] <= prefs["players"] <= game["maxp"]):
        return False
    if parser.abs_int(game["dur"] - prefs["dur"]) > DURATION_WINDOW:
        return False
    if parser.abs_int(game["cx"] - prefs["cx"]) > COMPLEXITY_WINDOW:
        return False
    return True


def rank_key(candidate):
    """Score descending, identifier ascending; stable and total."""
    return (-candidate["score"], candidate["id"])


def cmd_rec(store, tokens):
    """REC <limit>."""
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    limit = parser.parse_int(tokens[1])
    if limit is None:
        return ["ERR BAD_ARGS"]
    if limit < MIN_LIMIT or limit > MAX_LIMIT:
        return ["ERR BAD_LIMIT"]
    prefs = store["prefs"]
    candidates = []
    for game in store["games"]:
        if not eligible(game, prefs):
            continue
        candidates.append({"id": game["id"], "score": score_game(game, prefs)})
    candidates.sort(key=rank_key)
    shown = candidates[:limit]
    lines = ["REC " + str(len(shown))]
    for candidate in shown:
        lines.append("{} {}".format(candidate["id"], candidate["score"]))
    return lines
