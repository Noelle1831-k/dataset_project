"""stdin/stdout line-protocol router and process entry point."""
import sys

import lexer
from registry import Repository
from journal import JournalLog
from ops import OperationEngine


def run(stream):
    """Read commands until EOF or an explicit exit token."""
    repository = Repository()
    engine = OperationEngine(repository, JournalLog())
    handlers = {
        "ADD_ROAD": engine.add,
        "UPDATE_ROAD": engine.update,
        "REMOVE_ROAD": engine.remove,
        "INSPECT": engine.inspect,
        "ROUTE": engine.route,
        "FILTER": engine.filter,
        "LEADERBOARD": engine.leaderboard,
        "ROLLBACK": engine.rollback,
        "REPORT": engine.report,
    }
    for raw in stream:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        command, args = tokens[0], tokens[1:]
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR BAD_ARG")
                continue
            break
        handler = handlers.get(command)
        if handler is None:
            print("ERR UNKNOWN_CMD")
            continue
        for line in handler(args):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
