"""SportsTeamStats CLI entry point: stdin line protocol."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


class App(object):
    def __init__(self):
        self.store = store.Store()
        self.history = history.History()


def emit(text):
    print(text)


def commit(app, result):
    kind = result[0]
    before = result[1]
    extra = result[2] if len(result) > 2 else 0
    history.record(app, kind, before, extra)


def handle_add(app, argv):
    commit(app, mutations.add_game(app, argv))
    emit("OK ADD")


def handle_update(app, argv):
    commit(app, mutations.update_game(app, argv))
    emit("OK UPDATE")


def handle_delete(app, argv):
    commit(app, mutations.delete_game(app, argv))
    emit("OK DELETE")


def handle_goal(app, argv):
    commit(app, mutations.score_goals(app, argv))
    emit("OK GOAL")


def handle_query(app, argv):
    if len(argv) != 2:
        emit("ERR SYNTAX")
        return
    gid = parser.parse_positive(argv[1])
    if gid is None:
        emit("ERR ARG")
        return
    game = query.by_id(app, gid)
    if game is None:
        emit("ERR NO_ID")
        return
    emit(analytics.format_game(game))


def handle_top(app, argv):
    if len(argv) < 2 or len(argv) > 3:
        emit("ERR SYNTAX")
        return
    k = parser.parse_int(argv[1])
    if k is None or k <= 0:
        emit("ERR ARG")
        return
    floor = 0
    if len(argv) == 3:
        floor = parser.parse_non_negative(argv[2])
        if floor is None:
            emit("ERR ARG")
            return
    rows = query.filter_min_goals(app, floor)
    pairs = ranking.rank_positions(rows, k)
    if not pairs:
        emit("TOP empty")
        return
    for pos, game in pairs:
        emit(analytics.format_rank(pos, game))


def handle_stats(app, argv):
    if len(argv) > 2:
        emit("ERR SYNTAX")
        return
    team = None
    if len(argv) == 2:
        team = parser.parse_team(argv[1])
        if team is None:
            emit("ERR ARG")
            return
    rows = analytics.collect(app, team)
    emit(analytics.format_stats(rows, team))


def handle_undo(app, argv):
    if len(argv) != 1:
        emit("ERR SYNTAX")
        return
    try:
        gid = history.rollback(app)
    except mutations.MutationError as exc:
        emit(exc.code)
        return
    emit("OK UNDO %d" % gid)


HANDLERS = {
    "ADD": handle_add,
    "UPDATE": handle_update,
    "DELETE": handle_delete,
    "GOAL": handle_goal,
    "QUERY": handle_query,
    "TOP": handle_top,
    "STATS": handle_stats,
    "UNDO": handle_undo,
}


def dispatch(app, line):
    argv = parser.tokenize(line)
    if not argv:
        return True
    name = argv[0]
    if name == "QUIT":
        return False
    handler = HANDLERS.get(name)
    if handler is None:
        emit("ERR SYNTAX")
        return True
    try:
        handler(app, argv)
    except mutations.MutationError as exc:
        emit(exc.code)
    return True


def main():
    app = App()
    for raw in sys.stdin:
        if not dispatch(app, raw):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
