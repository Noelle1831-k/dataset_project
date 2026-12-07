"""Command router and the stdin -> stdout execution loop."""

import sys

try:
    from . import analytics, history, mutations, parser, query, ranking
    from .store import Store
except ImportError:
    import analytics
    import history
    import mutations
    import parser
    import query
    import ranking
    from store import Store



def cmd_undo(store, stack, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    return stack.rewind(store)


COMMANDS = {
    "CAR": mutations.cmd_car,
    "TRACK": mutations.cmd_track,
    "RUN": mutations.cmd_run,
    "UNDO": cmd_undo,
    "BEST": ranking.cmd_best,
    "QUERY": query.cmd_query,
    "STATS": analytics.cmd_stats,
}


def dispatch(store, stack, tokens):
    """Return the reply lines, or None when the session must terminate."""
    name = parser.command_name(tokens)
    if name is None:
        return []
    if name == "QUIT":
        return None
    handler = COMMANDS.get(name)
    if handler is None:
        return ["ERR UNKNOWN"]
    return handler(store, stack, tokens)


def serve(stream):
    store = store_factory()
    stack = history.UndoStack()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        reply = dispatch(store, stack, tokens)
        if reply is None:
            return 0
        for row in reply:
            print(row)
    return 0


def store_factory():
    return Store()


def main(argv=None):
    return serve(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
