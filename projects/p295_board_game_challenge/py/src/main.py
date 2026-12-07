"""stdin -> stdout command router and execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import parser as P
import store as S
import mutations as M
import history as H
from query import range_query
from query import shortest_path
from ranking import rank_query
from analytics import stats_line

SCENARIO_MIN = 1
SCENARIO_MAX = 5

KNOWN_VERBS = ("INIT", "PLACE", "MOVE", "UNDO", "QUERY", "PATH", "RANK",
               "STATS", "QUIT")


def handle_init(board, hist, tokens):
    args = P.parse_args(tokens[1:], 3)
    if args is None:
        return "ERR ARGS"
    scenario = args[0]
    rows = args[1]
    cols = args[2]
    if scenario < SCENARIO_MIN or scenario > SCENARIO_MAX:
        return "ERR RANGE"
    if not P.valid_dimension(rows, P.MAX_ROWS):
        return "ERR RANGE"
    if not P.valid_dimension(cols, P.MAX_COLS):
        return "ERR RANGE"
    S.init_board(board, scenario, rows, cols)
    hist.clear()
    return "OK INIT %d %d %d %d" % (scenario, rows, cols, board.energy)


def dispatch(board, hist, tokens):
    """Route one tokenised command to its handler."""
    verb = P.verb_of(tokens)
    if verb not in KNOWN_VERBS:
        return "ERR CMD"
    if verb == "INIT":
        return handle_init(board, hist, tokens)
    if not board.active():
        return "ERR NOINIT"
    if verb == "PLACE":
        args = P.parse_args(tokens[1:], 3)
        if args is None:
            return "ERR ARGS"
        return M.do_place(board, hist, args[0], args[1], args[2])
    if verb == "MOVE":
        args = P.parse_args(tokens[1:], 2)
        if args is None:
            return "ERR ARGS"
        return M.do_move(board, hist, args[0], args[1])
    if verb == "UNDO":
        if len(tokens) != 1:
            return "ERR ARGS"
        return hist.undo(board)
    if verb == "QUERY":
        args = P.parse_args(tokens[1:], 4)
        if args is None:
            return "ERR ARGS"
        return range_query(board, args[0], args[1], args[2], args[3])
    if verb == "PATH":
        args = P.parse_args(tokens[1:], 2)
        if args is None:
            return "ERR ARGS"
        return shortest_path(board, args[0], args[1])
    if verb == "RANK":
        args = P.parse_args(tokens[1:], 1)
        if args is None:
            return "ERR ARGS"
        return rank_query(board, args[0])
    if verb == "STATS":
        if len(tokens) != 1:
            return "ERR ARGS"
        return stats_line(board)
    return "ERR CMD"


def main():
    board = S.Board()
    hist = H.History()
    for raw in sys.stdin:
        tokens = P.tokenize(raw)
        if not tokens:
            continue
        if P.verb_of(tokens) == "QUIT":
            break
        print(dispatch(board, hist, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
