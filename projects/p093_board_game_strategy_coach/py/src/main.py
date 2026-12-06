"""Command router and stdin -> stdout execution loop."""

import sys

from store import Game
from mutations import cmd_init, cmd_move, cmd_set
from history import cmd_undo
from ranking import cmd_state
from query import cmd_query
from analytics import cmd_eval, cmd_stats
from parser import split_line, upper_token


def build_table():
    """Single dispatch table shared by the loop and by diagnostics."""
    return {
        "INIT": cmd_init,
        "SET": cmd_set,
        "MOVE": cmd_move,
        "UNDO": cmd_undo,
        "EVAL": cmd_eval,
        "STATE": cmd_state,
        "QUERY": cmd_query,
        "STATS": cmd_stats,
    }


def run_stream(lines, table=None):
    """Consume raw lines, ignoring blanks, and return output lines."""
    handlers = build_table() if table is None else table
    game = Game()
    emitted = []
    for raw in lines:
        tokens = split_line(raw)
        if not tokens:
            continue
        verb = upper_token(tokens[0])
        if verb == "QUIT":
            break
        handler = handlers.get(verb)
        if handler is None:
            emitted.append("ERR UNKNOWN_CMD")
            continue
        for line in handler(game, tokens):
            emitted.append(line)
    return emitted


def main():
    output = run_stream(sys.stdin)
    for line in output:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
