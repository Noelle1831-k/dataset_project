"""State transitions: CREATE, FLIP and REMOVE."""

import parser
import store
from history import push_history, restore_history


def err(code):
    return ["ERR " + code]


def handle_create(store_map, args):
    if not parser.expect_arity(args, 4, 4):
        return err("ARG_COUNT")
    gid = args[0]
    theme = args[1].lower()
    rows = parser.to_int(args[2])
    cols = parser.to_int(args[3])
    if not parser.is_id(gid):
        return err("SYNTAX")
    if not store.theme_exists(theme):
        return err("THEME")
    if rows is None or cols is None or not store.validate_dims(rows, cols):
        return err("DIM")
    if store.find_game(store_map, gid) is not None:
        return err("EXISTS")
    game = store.create_game(gid, theme, rows, cols)
    if not store.add_game(store_map, game):
        return err("LIMIT")
    return ["OK CREATED " + gid + " " + str(game["count"])]


def handle_flip(store_map, args):
    if not parser.expect_arity(args, 2, 2):
        return err("ARG_COUNT")
    gid = args[0]
    game = store.find_game(store_map, gid)
    if game is None:
        return err("NO_GAME")
    if game["status"] == "won":
        return err("STATUS")
    card = parser.parse_index(args[1], game["count"])
    if card < 0:
        return err("INDEX")
    if game["state"][card] != 0:
        return err("CARD_STATE")
    push_history(game)
    game["state"][card] = 1
    symbol = game["cards"][card]
    if game["pending"] < 0:
        game["pending"] = card
        return ["OK REVEAL " + gid + " " + str(card) + " " + symbol]
    first = game["pending"]
    game["pending"] = -1
    game["moves"] += 1
    if game["cards"][first] == symbol:
        game["state"][first] = 2
        game["state"][card] = 2
        game["matches"] += 1
        game["streak"] += 1
        if game["streak"] > game["best"]:
            game["best"] = game["streak"]
        game["score"] += 100 + 25 * game["streak"]
        lines = ["OK MATCH " + gid + " " + str(card) + " " + symbol + " " + str(game["score"])]
        if game["matches"] == game["count"] // 2:
            game["status"] = "won"
            lines.append("OK WIN " + gid + " " + str(game["score"]) + " " + str(game["moves"]))
        return lines
    game["state"][first] = 0
    game["state"][card] = 0
    game["streak"] = 0
    game["score"] = max(0, game["score"] - 10)
    return ["OK MISS " + gid + " " + str(card) + " " + symbol + " " + str(game["score"])]


def handle_undo(store_map, args):
    if not parser.expect_arity(args, 1, 1):
        return err("ARG_COUNT")
    game = store.find_game(store_map, args[0])
    if game is None:
        return err("NO_GAME")
    if not restore_history(game):
        return err("NO_HISTORY")
    return ["OK UNDO " + game["id"] + " " + str(game["score"])]


def handle_remove(store_map, args):
    if not parser.expect_arity(args, 1, 1):
        return err("ARG_COUNT")
    gid = args[0]
    if not store.remove_game(store_map, gid):
        return err("NO_GAME")
    return ["OK REMOVED " + gid]
