"""Speed Shift CLI entry point: stdin line protocol to stdout."""

import sys

from parser import CliError, split_line
import analytics
import history
import mutations
import query
import ranking
import store


def dispatch(engine, tokens):
    """Route one tokenized command; returns output lines or None for QUIT."""
    command = tokens[0].upper()
    if command == "CAR":
        return mutations.car_command(engine, tokens)
    if command == "TRACK":
        return mutations.track_command(engine, tokens)
    if command == "RUN":
        return mutations.run_command(engine, tokens)
    if command == "UNDO":
        return history.undo_command(engine, tokens)
    if command == "TOP":
        return ranking.top_command(engine, tokens)
    if command == "LIST":
        return query.list_command(engine, tokens)
    if command == "STATS":
        return analytics.stats_command(engine, tokens)
    if command == "STATE":
        return analytics.state_command(engine, tokens)
    if command == "QUIT":
        if len(tokens) > 1:
            raise CliError("EXTRA_ARGS")
        return None
    raise CliError("UNKNOWN")


def main():
    """Drain stdin; every command yields a block, every error a single line."""
    engine = store.new_engine()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        try:
            result = dispatch(engine, tokens)
        except CliError as err:
            print("ERR " + err.code)
            continue
        if result is None:
            break
        for row in result:
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
