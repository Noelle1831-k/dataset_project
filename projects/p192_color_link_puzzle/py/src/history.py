import parser
import store

MAX_HISTORY = 512


def pending(game):
    return len(game.history)


def trim(game):
    while pending(game) >= MAX_HISTORY:
        game.history.pop(0)


def record(game):
    trim(game)
    game.history.append(store.make_snapshot(game))


def undo(game, tokens):
    if len(tokens) != 1:
        return parser.fail("ARGS")
    if not game.initialized:
        return parser.fail("NOSTATE")
    if pending(game) == 0:
        return parser.fail("UNDO_EMPTY")
    snap = game.history.pop()
    store.restore_snapshot(game, snap)
    return "OK UNDO %d %d %d" % (game.score, game.moves, game.links)
