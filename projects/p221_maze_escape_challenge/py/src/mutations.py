"""Create, move and completion transitions with invariant checks."""

import history
from parser import parse_direction, parse_level
from store import DELTAS, Run


def start_level(game, token):
    level = parse_level(token)
    if level is None:
        return "ERR ARG"
    history.clear(game)
    history.push(game)
    game.level = level
    game.active = True
    game.completed = False
    game.row = game.levels[level - 1].start[0]
    game.col = game.levels[level - 1].start[1]
    game.ticks = 0
    game.moves = 0
    maze = game.levels[level - 1]
    return "OK INIT level=%d rows=%d cols=%d start=1,1 exit=%d,%d" % (
        level,
        maze.rows,
        maze.cols,
        maze.exit[0],
        maze.exit[1],
    )


def move_player(game, token):
    direction = parse_direction(token)
    if direction is None:
        return "ERR ARG"
    if not game.active:
        return "ERR STATE"
    if game.completed:
        return "ERR DONE"
    history.push(game)
    game.ticks += 1
    dr, dc = DELTAS[direction]
    nr = game.row + dr
    nc = game.col + dc
    maze = game.levels[game.level - 1]
    if nr < 0 or nr >= maze.rows or nc < 0 or nc >= maze.cols:
        return "ERR BLOCKED"
    if maze.grid[nr][nc] == "#":
        return "ERR BLOCKED"
    game.row = nr
    game.col = nc
    game.moves += 1
    status = "ACTIVE"
    if (nr, nc) == maze.exit:
        game.completed = True
        status = "COMPLETE"
        run = Run(len(game.runs) + 1, game.level, game.ticks, game.moves)
        game.runs.append(run)
    return "OK MOVE dir=%s row=%d col=%d ticks=%d moves=%d status=%s" % (
        direction,
        game.row,
        game.col,
        game.ticks,
        game.moves,
        status,
    )
