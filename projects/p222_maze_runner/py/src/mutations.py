"""State transitions: INIT, SET, MOVE and NEXT with invariant checks."""

from parser import OPEN, STAR, EXIT, parse_int, parse_dir, parse_cell_type
from store import MAX_DIM

STAR_POINTS = 10
BONUS_BASE = 100
BONUS_STEP = 2


def cmd_init(game, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    rows = parse_int(args[0])
    cols = parse_int(args[1])
    if rows is None or cols is None:
        return "ERR ARGS"
    if rows < 1 or cols < 1 or rows > MAX_DIM or cols > MAX_DIM:
        return "ERR RANGE"
    game.inited = True
    game.level = 1
    game.score = 0
    game.tot_ticks = 0
    game.tot_moves = 0
    game.tot_blocked = 0
    game.tot_stars = 0
    game.reset_level(rows, cols)
    history.clear()
    return "INIT %d %d %d %d" % (rows, cols, rows - 1, cols - 1)


def cmd_set(game, args):
    if len(args) != 3:
        return "ERR ARGS"
    r = parse_int(args[0])
    c = parse_int(args[1])
    if r is None or c is None:
        return "ERR ARGS"
    kind = parse_cell_type(args[2])
    if kind is None:
        return "ERR TYPE"
    if r < 0 or c < 0 or r >= game.rows or c >= game.cols:
        return "ERR RANGE"
    game.put(r, c, kind)
    return "OK %d %d %d" % (r, c, kind)


def move_blocked(game, nr, nc):
    if nr < 0 or nc < 0 or nr >= game.rows or nc >= game.cols:
        return True
    return game.cell(nr, nc) == 1


def cmd_move(game, history, args):
    if game.completed:
        return "ERR STATE"
    if len(args) != 1:
        return "ERR ARGS"
    step = parse_dir(args[0])
    if step is None:
        return "ERR DIR"
    dr, dc = step
    nr = game.pr + dr
    nc = game.pc + dc
    game.ticks += 1
    game.tot_ticks += 1
    if move_blocked(game, nr, nc):
        game.blocked += 1
        game.tot_blocked += 1
        history.record(game)
        return "BLOCKED %d" % game.blocked
    prior = game.cell(nr, nc)
    history.record(game, nr, nc, prior)
    game.pr = nr
    game.pc = nc
    game.moves += 1
    game.tot_moves += 1
    if prior == STAR:
        game.score += STAR_POINTS
        game.stars += 1
        game.tot_stars += 1
        game.put(nr, nc, OPEN)
    if prior == EXIT:
        game.completed = True
        bonus = BONUS_BASE - BONUS_STEP * game.ticks
        if bonus < 0:
            bonus = 0
        game.score += bonus
        return "WIN %d %d %d %d" % (nr, nc, game.score, game.ticks)
    return "MOVE %d %d %d" % (nr, nc, game.score)


def cmd_next(game, history, args):
    if len(args) != 0:
        return "ERR ARGS"
    if not game.completed:
        return "ERR STATE"
    game.level += 1
    rows = game.rows + 1
    cols = game.cols + 1
    if rows > MAX_DIM:
        rows = MAX_DIM
    if cols > MAX_DIM:
        cols = MAX_DIM
    game.reset_level(rows, cols)
    history.clear()
    return "NEXT %d %d %d" % (game.level, rows, cols)
