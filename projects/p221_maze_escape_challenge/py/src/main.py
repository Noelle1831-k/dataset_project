"""Line-protocol dispatcher and standard-input execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def status_name(game):
    if not game.active:
        return "IDLE"
    if game.completed:
        return "COMPLETE"
    return "ACTIVE"


def undo_line(game):
    if not history.undo(game):
        return "ERR UNDO_EMPTY"
    return "OK UNDO level=%d row=%d col=%d ticks=%d moves=%d status=%s" % (
        game.level,
        game.row,
        game.col,
        game.ticks,
        game.moves,
        status_name(game),
    )


def dispatch(game, name, args):
    if name == "INIT":
        return [mutations.start_level(game, args[0])]
    if name == "MOVE":
        return [mutations.move_player(game, args[0])]
    if name == "UNDO":
        return [undo_line(game)]
    if name == "STATE":
        return [query.state_line(game)]
    if name == "MAP":
        return query.map_region(game, args)
    if name == "RANK":
        return ranking.rank_lines(game, args[0])
    if name == "STATS":
        return [analytics.stats_line(game)]
    return []


def run():
    game = store.Game()
    for line in sys.stdin:
        tokens = parser.split_line(line)
        if not tokens:
            continue
        name, args, error = parser.parse_command(tokens)
        if error is not None:
            print("ERR " + error)
            continue
        if name == "QUIT":
            break
        for output in dispatch(game, name, args):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(run())
