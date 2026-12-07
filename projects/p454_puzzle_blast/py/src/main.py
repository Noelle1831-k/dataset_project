"""Puzzle Blast stdin-to-stdout command router and simulation loop."""

import sys

from parser import parse_command, parse_int, parse_ints, parse_best
from store import create_game, snapshot
from mutations import apply_move
from history import record, undo
from query import query_row, query_col, query_cell, count_color, find_color
from ranking import best_moves
from analytics import report_stats


def error(code):
    return ["ERR " + code]


def setup(args):
    values = parse_ints(args, 4)
    if values is None:
        return None, error("INIT_ARGS")
    n, colors, moves, target = values
    if not (3 <= n <= 9):
        return None, error("INIT_ARGS")
    if not (3 <= colors <= 6):
        return None, error("INIT_ARGS")
    if not (1 <= moves <= 200):
        return None, error("INIT_ARGS")
    if not (1 <= target <= 100000):
        return None, error("INIT_ARGS")
    game = create_game(n, colors, moves, target)
    line = "OK INIT n={} colors={} moves={} target={}".format(
        n, colors, moves, target
    )
    return game, [line]


def move(game, args):
    if game is None:
        return error("NO_GAME")
    values = parse_ints(args, 4)
    if values is None:
        return error("ARGS")
    saved = snapshot(game)
    status, data = apply_move(game, *values)
    if status != "OK":
        return [status]
    record(game, saved)
    lines = [
        "MOVE ok score={} moves={} cleared={} combo={}".format(
            game["score"], game["moves"], data["blocks"], data["combo"]
        )
    ]
    if data["level_up"]:
        lines.append(
            "LEVEL level={} target={} moves={}".format(
                game["level"], game["target"], game["moves"]
            )
        )
    if game["game_over"]:
        lines.append("OVER")
    return lines


def state(game):
    if game is None:
        return error("NO_GAME")
    status = "OVER" if game["game_over"] else "PLAY"
    return [
        "STATE level={} score={} moves={} target={} colors={} n={} combo={} status={}".format(
            game["level"],
            game["score"],
            game["moves"],
            game["target"],
            game["colors"],
            game["n"],
            game["last_combo"],
            status,
        )
    ]


def query(game, args):
    if game is None:
        return error("NO_GAME")
    if len(args) == 0:
        return error("ARGS")
    kind = args[0].upper()
    tail = args[1:]
    if kind in ("ROW", "COL", "COUNT", "FIND"):
        values = parse_ints(tail, 1)
        if values is None:
            return error("ARGS")
        number = values[0]
        if kind == "ROW":
            line = query_row(game, number)
            return [line] if line is not None else error("BAD_CELL")
        if kind == "COL":
            line = query_col(game, number)
            return [line] if line is not None else error("BAD_CELL")
        if kind == "COUNT":
            total = count_color(game, number)
            return error("BAD_COLOR") if total is None else [
                "COUNT {} {}".format(number, total)
            ]
        found = find_color(game, number)
        if found is None:
            return error("BAD_COLOR")
        return ["FIND {} {}".format(number, len(found))] + found
    if kind == "CELL":
        values = parse_ints(tail, 2)
        if values is None:
            return error("ARGS")
        line = query_cell(game, values[0], values[1])
        return [line] if line is not None else error("BAD_CELL")
    return error("ARGS")


def best(game, args):
    if game is None:
        return error("NO_GAME")
    limit = parse_best(args)
    if limit is None:
        return error("ARGS")
    return best_moves(game, limit)


def dispatch(game, verb, args):
    if verb == "INIT":
        new_game, lines = setup(args)
        if new_game is None:
            return game, lines
        return new_game, lines
    if verb == "MOVE":
        return game, move(game, args)
    if verb == "UNDO":
        if game is None:
            return game, error("NO_GAME")
        if len(args) != 0:
            return game, error("ARGS")
        saved = undo(game)
        if saved is None:
            return game, error("NO_UNDO")
        return game, ["UNDO ok score={} moves={}".format(saved["score"], saved["moves"])]
    if verb == "STATE":
        return game, state(game)
    if verb == "QUERY":
        return game, query(game, args)
    if verb == "BEST":
        return game, best(game, args)
    if verb == "STATS":
        if game is None:
            return game, error("NO_GAME")
        if len(args) != 0:
            return game, error("ARGS")
        return game, report_stats(game)
    return game, error("UNKNOWN")


def run():
    game = None
    for raw in sys.stdin:
        verb, args = parse_command(raw)
        if verb == "":
            continue
        if verb == "QUIT":
            break
        game, lines = dispatch(game, verb, args)
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
