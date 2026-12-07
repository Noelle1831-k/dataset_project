"""stdin/stdout command dispatcher for the block matcher."""

import sys

from analytics import stats_text
from history import undo
from mutations import apply_swap
from parser import parse_ints, split_line, token_error, valid_init, valid_rank
from query import cell_query, state_query
from ranking import rank_query
from store import create_game


def handle_init(tokens):
    error = token_error(tokens, 5)
    if error:
        return error, None, False
    values = parse_ints(tokens, 5)
    if values is None:
        return "ERR ARGS", None, False
    rows, cols, moves, level, seed = values
    if not valid_init(rows, cols, moves, level, seed):
        return "ERR RANGE", None, False
    game = create_game(rows, cols, moves, level, seed)
    text = "OK INIT rows={} cols={} moves={} level={} target={}".format(
        rows, cols, moves, level, game.target
    )
    return text, game, False


def dispatch(game, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        return handle_init(tokens)
    if command == "QUIT":
        if len(tokens) != 1:
            return "ERR ARGS", game, False
        return "BYE", game, True
    if game is None:
        return "ERR NO_STATE", None, False
    if command == "SWAP":
        error = token_error(tokens, 4)
        if error:
            return error, game, False
        values = parse_ints(tokens, 4)
        if values is None:
            return "ERR ARGS", game, False
        code, data = apply_swap(game, *values)
        if code != "OK":
            return code, game, False
        text = (
            "OK SWAP gain={} score={} moves={} combo={} cleared={}"
        ).format(
            data["gain"], data["score"], data["moves"],
            data["combo"], data["cleared"]
        )
        return text, game, False
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARGS", game, False
        if not undo(game):
            return "ERR NO_UNDO", game, False
        text = "OK UNDO score={} moves={} cleared={}".format(
            game.score, game.moves, game.total_cleared
        )
        return text, game, False
    if command == "CELL":
        error = token_error(tokens, 2)
        if error:
            return error, game, False
        values = parse_ints(tokens, 2)
        if values is None:
            return "ERR ARGS", game, False
        return cell_query(game, values[0], values[1]), game, False
    if command == "STATE":
        if len(tokens) != 1:
            return "ERR ARGS", game, False
        return state_query(game), game, False
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR ARGS", game, False
        return stats_text(game), game, False
    if command == "RANK":
        error = token_error(tokens, 1)
        if error:
            return error, game, False
        values = parse_ints(tokens, 1)
        if values is None:
            return "ERR ARGS", game, False
        if not valid_rank(values[0]):
            return "ERR RANK_K", game, False
        return rank_query(game, values[0]), game, False
    return "ERR UNKNOWN", game, False


def run():
    game = None
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        text, game, stop = dispatch(game, tokens)
        if text:
            print(text)
        if stop:
            break


if __name__ == "__main__":
    run()
