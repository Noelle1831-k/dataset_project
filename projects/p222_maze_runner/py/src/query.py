"""Read-only queries: STATE and PATH over the breadth-first distance field."""

from parser import parse_int
from store import UNREACHABLE


def cmd_state(game, args):
    if len(args) != 0:
        return "ERR ARGS"
    return "STATE %d %d %d %d %d %d %d %d" % (
        game.level,
        game.pr,
        game.pc,
        game.score,
        game.ticks,
        game.moves,
        game.stars,
        1 if game.completed else 0,
    )


def path_distance(game, target_r, target_c):
    field = game.distances()
    if not game.in_bounds(target_r, target_c):
        return UNREACHABLE
    return field[game.index(target_r, target_c)]


def cmd_path(game, args):
    if len(args) != 2:
        return "ERR ARGS"
    r = parse_int(args[0])
    c = parse_int(args[1])
    if r is None or c is None:
        return "ERR ARGS"
    if r < 0 or c < 0 or r >= game.rows or c >= game.cols:
        return "ERR RANGE"
    dist = path_distance(game, r, c)
    if dist == UNREACHABLE:
        return "NOPATH"
    return "PATH %d" % dist


def reachable_stars(game):
    field = game.distances()
    found = []
    for r in range(game.rows):
        for c in range(game.cols):
            if game.cell(r, c) != 2:
                continue
            dist = field[game.index(r, c)]
            if dist == UNREACHABLE:
                continue
            found.append((dist, r, c))
    return found
