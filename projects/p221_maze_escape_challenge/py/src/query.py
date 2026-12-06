"""State inspection and bounded rectangular map scans."""

import history
from parser import parse_int


def state_line(game):
    if not game.active:
        return "STATE level=0 row=0 col=0 moves=0 ticks=0 status=IDLE history=0 runs=%d" % (
            len(game.runs),
        )
    status = "COMPLETE" if game.completed else "ACTIVE"
    return "STATE level=%d row=%d col=%d moves=%d ticks=%d status=%s history=%d runs=%d" % (
        game.level,
        game.row,
        game.col,
        game.moves,
        game.ticks,
        status,
        history.depth(game),
        len(game.runs),
    )


def map_region(game, args):
    if not game.active:
        return ["ERR STATE"]
    values = [parse_int(token) for token in args]
    if any(value is None for value in values):
        return ["ERR ARG"]
    r1, c1, r2, c2 = values
    maze = game.levels[game.level - 1]
    if r1 < 0 or c1 < 0 or r2 >= maze.rows or c2 >= maze.cols:
        return ["ERR BOUNDS"]
    if r1 > r2 or c1 > c2:
        return ["ERR BOUNDS"]
    lines = []
    row = r1
    while row <= r2:
        chars = []
        col = c1
        while col <= c2:
            chars.append(game.cell_char(row, col))
            col += 1
        lines.append("".join(chars))
        row += 1
    return lines
