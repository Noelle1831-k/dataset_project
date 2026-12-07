"""stdin -> stdout command router for the lights puzzle engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

NO_ARGS_HANDLERS = ("UNDO", "SOLVE", "STATE", "COUNT", "EVAL", "STATS")


def dispatch(toks, board, hist, stats):
    cmd = toks[0]
    if cmd == "INIT":
        ok, rows, cols = parser.parse_dims(toks[1:])
        if not ok:
            return ["ERR ARG"]
        return [mutations.do_init(board, hist, stats, rows, cols)]
    if cmd == "SET":
        if len(toks) != 4:
            return ["ERR ARG"]
        ok, r, c = parser.parse_cell(toks[1:3])
        ok_v, value = parser.parse_value(toks, 3)
        if not ok or not ok_v:
            return ["ERR ARG"]
        return [mutations.do_set(board, hist, stats, r, c, value)]
    if cmd == "CLICK":
        if len(toks) != 3:
            return ["ERR ARG"]
        ok, r, c = parser.parse_cell(toks[1:3])
        if not ok:
            return ["ERR ARG"]
        return [mutations.do_click(board, hist, stats, r, c)]
    if cmd in NO_ARGS_HANDLERS and len(toks) != 1:
        return ["ERR ARG"]
    if not board.active:
        return ["ERR STATE"]
    if cmd == "UNDO":
        return [mutations.do_undo(board, hist, stats)]
    if cmd == "SOLVE":
        stats.solves += 1
        return ranking.solve_report(board)
    if cmd == "STATE":
        return query.render_state(board)
    if cmd == "COUNT":
        return [query.count_report(board)]
    if cmd == "EVAL":
        return [analytics.eval_report(board)]
    if cmd == "STATS":
        return [analytics.stats_report(board, hist, stats)]
    return ["ERR CMD"]


def run():
    board = store.Board()
    hist = history.History()
    stats = analytics.Stats()
    for line in sys.stdin:
        toks = parser.tokenize(line)
        if len(toks) == 0:
            continue
        if toks[0] == "QUIT":
            if len(toks) != 1:
                print("ERR ARG")
                continue
            return 0
        for out_line in dispatch(toks, board, hist, stats):
            print(out_line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
