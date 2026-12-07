"""stdin-to-stdout command router for Block Puzzle Challenge."""

import sys

from journal import Journal
from lexer import LexError, ensure_keys, lex_line, parse_int
from metrics import render_state, stats
from ops import init_game, place_block, undo_moves
from registry import Registry
from search import query_runs


def show_state(registry, args):
    """Resolve an explicit run or the active run and format its board."""
    ensure_keys(args, ("run",))
    run_id = parse_int(args, "run", low=1)
    if run_id is None:
        run = registry.active()
        if run is None:
            raise LexError("NO_ACTIVE")
    else:
        run = registry.get(run_id)
        if run is None:
            raise LexError("RUN_NOT_FOUND")
    return render_state(run)


def dispatch(command, args, registry, journal):
    """Route one parsed command and return (output lines, stop flag)."""
    if command == "INIT":
        return init_game(registry, journal, args), False
    if command == "PLACE":
        return place_block(registry, journal, args), False
    if command == "UNDO":
        return undo_moves(registry, journal, args), False
    if command == "STATE":
        return show_state(registry, args), False
    if command == "QUERY":
        return query_runs(registry, args), False
    if command == "STATS":
        return stats(registry, args), False
    if command in ("EXIT", "QUIT"):
        ensure_keys(args, ())
        return [], True
    raise LexError("UNKNOWN_COMMAND")


def main():
    """Consume protocol lines until EXIT, QUIT, or end of input."""
    registry = Registry()
    journal = Journal()
    for raw in sys.stdin:
        try:
            parsed = lex_line(raw)
            if parsed is None:
                continue
            command, args = parsed
            lines, stop = dispatch(command, args, registry, journal)
            for line in lines:
                print(line)
            if stop:
                break
        except LexError as error:
            print("ERR %s" % error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
