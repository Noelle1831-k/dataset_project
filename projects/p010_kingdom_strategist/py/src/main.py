"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

KNOWN = ("INIT", "BUILD", "TRAIN", "TURN", "MARCH", "UNDO", "RANK", "STATS")


def bounded(text, low, high):
    """Return (value, error_code) for one ranged integer argument."""
    value = parser.parse_int(text)
    if value is None:
        return (None, "SYNTAX")
    if value < low or value > high:
        return (None, "ARGS")
    return (value, None)


def emit(text):
    """Single stdout sink keeps output ordering deterministic."""
    print(text)


def handle_init(app, tokens):
    """INIT resets the whole world and clears history."""
    if len(tokens) != 5:
        emit("ERR SYNTAX")
        return
    values = []
    for token in tokens[1:]:
        value = parser.parse_int(token)
        if value is None:
            emit("ERR SYNTAX")
            return
        if value < 0 or value > 1000000:
            emit("ERR ARGS")
            return
        values.append(value)
    store.reset_world(app, values[0], values[1], values[2], values[3])
    history.clear(app)
    emit("OK INIT")


def handle_build(app, tokens):
    """BUILD <type> <count>."""
    if len(tokens) != 3:
        emit("ERR SYNTAX")
        return
    building = parser.building_index(tokens[1])
    if building < 0:
        emit("ERR ARGS")
        return
    count, error = bounded(tokens[2], 1, 100)
    if error is not None:
        emit("ERR " + error)
        return
    failure = mutations.do_build(app, building, count)
    if failure is not None:
        emit("ERR " + failure)
        return
    total = query.total_buildings(app.kingdoms[0])
    emit("OK BUILD %s %d %d" % (tokens[1], count, total))


def handle_train(app, tokens):
    """TRAIN <unit> <count>."""
    if len(tokens) != 3:
        emit("ERR SYNTAX")
        return
    unit = parser.unit_index(tokens[1])
    if unit < 0:
        emit("ERR ARGS")
        return
    count, error = bounded(tokens[2], 1, 500)
    if error is not None:
        emit("ERR " + error)
        return
    failure = mutations.do_train(app, unit, count)
    if failure is not None:
        emit("ERR " + failure)
        return
    total = store.army_total(app.kingdoms[0])
    emit("OK TRAIN %s %d %d" % (tokens[1], count, total))


def handle_turn(app, tokens):
    """TURN <n> advances n deterministic ticks."""
    if len(tokens) != 2:
        emit("ERR SYNTAX")
        return
    ticks, error = bounded(tokens[1], 1, 50)
    if error is not None:
        emit("ERR " + error)
        return
    mutations.do_turn(app, ticks)
    player = app.kingdoms[0]
    emit("OK TURN %d %d %d" % (app.tick, player.gold, player.food))


def handle_march(app, tokens):
    """MARCH <target> <unit> <count>."""
    if len(tokens) != 4:
        emit("ERR SYNTAX")
        return
    unit = parser.unit_index(tokens[2])
    if unit < 0:
        emit("ERR ARGS")
        return
    count, error = bounded(tokens[3], 1, 500)
    if error is not None:
        emit("ERR " + error)
        return
    outcome = mutations.do_march(app, tokens[1], unit, count)
    if isinstance(outcome, str):
        emit("ERR " + outcome)
        return
    result, lost, defender_lost, lands = outcome
    emit("OK MARCH %s %s %d %d %d" % (tokens[1], result, lost, defender_lost, lands))


def handle_undo(app, tokens):
    """UNDO restores the newest snapshot."""
    if len(tokens) != 1:
        emit("ERR SYNTAX")
        return
    if not history.undo(app):
        emit("ERR HISTORY")
        return
    emit("OK UNDO %d" % history.depth(app))


def handle_rank(app, tokens):
    """RANK prints the full ordered standings."""
    if len(tokens) != 1:
        emit("ERR SYNTAX")
        return
    position = 1
    for kingdom in ranking.order(app):
        emit("RANK %d %s %d %d %d %d" % (position, kingdom.kid,
             ranking.score(kingdom), store.army_total(kingdom),
             kingdom.lands, kingdom.gold))
        position += 1
    emit("END")


def handle_stats(app, tokens):
    """STATS prints aggregate army and score figures."""
    if len(tokens) != 1:
        emit("ERR SYNTAX")
        return
    for line in analytics.stats_lines(app):
        emit(line)
    emit("END")


def dispatch(app, tokens):
    """Route one tokenized line; INIT is the only pre-init command."""
    command = parser.command_of(tokens)
    if command not in KNOWN:
        emit("ERR UNKNOWN")
        return
    if not app.initialized and command != "INIT":
        emit("ERR STATE")
        return
    if command == "INIT":
        handle_init(app, tokens)
    elif command == "BUILD":
        handle_build(app, tokens)
    elif command == "TRAIN":
        handle_train(app, tokens)
    elif command == "TURN":
        handle_turn(app, tokens)
    elif command == "MARCH":
        handle_march(app, tokens)
    elif command == "UNDO":
        handle_undo(app, tokens)
    elif command == "RANK":
        handle_rank(app, tokens)
    else:
        handle_stats(app, tokens)


def main():
    """Read stdin lines until EOF or QUIT and always exit cleanly."""
    app = store.create_app()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if parser.is_quit(tokens):
            break
        dispatch(app, tokens)
    return 0


if __name__ == "__main__":
    sys.exit(main())
