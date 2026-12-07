"""Command router and stdin to stdout CLI loop."""

import sys

from domain import DomainError, is_sport
from lexer import LexError, decode_int, require_arity, parse_line
from ops import new_engine
import search

EXIT_WORDS = ("EXIT", "QUIT")
ARITY = {
    "REGISTER": 2,
    "CAPTURE": 4,
    "EVAL": 1,
    "FILTER": 2,
    "LEADERBOARD": 1,
    "REPORT": 1,
    "ROLLBACK": 1,
    "STATE": 0,
}


def dispatch(engine, command, args):
    """Route one parsed command and return (stop, output_lines)."""
    if command in EXIT_WORDS:
        return True, []
    if command not in ARITY:
        raise LexError("UNKNOWN_CMD")
    require_arity(args, ARITY[command])
    if command == "REGISTER":
        return False, engine.register(args)
    if command == "CAPTURE":
        return False, engine.capture(args)
    if command == "EVAL":
        return False, engine.evaluate(args)
    if command == "REPORT":
        return False, engine.report(args)
    if command == "ROLLBACK":
        return False, engine.rollback(args)
    if command == "FILTER":
        return False, run_filter(engine, args)
    if command == "LEADERBOARD":
        return False, run_leaderboard(engine, args)
    return False, run_state(engine)


def run_filter(engine, args):
    """Validate FILTER arguments and render the result block."""
    sport = search.resolve_sport(args[0])
    min_score = decode_int(args[1], 0, 10000)
    return search.render_filter(engine.repo, sport, min_score)


def run_leaderboard(engine, args):
    """Validate the leaderboard depth and render the ranked block."""
    limit = decode_int(args[0], 1, 100)
    return search.render_leaderboard(engine.repo, limit)


def run_state(engine):
    """Render the global aggregate state line."""
    return [
        "OK STATE athletes={0} samples={1} scored={2} seq={3}".format(
            engine.repo.size(),
            engine.repo.sample_total,
            engine.repo.scored_count(),
            engine.journal.size(),
        )
    ]


def run(raw_lines):
    """Execute the line protocol and return the collected output lines."""
    engine = new_engine()
    output = []
    stop = False
    for raw in raw_lines:
        if stop:
            break
        try:
            command, args = parse_line(raw)
        except LexError as err:
            output.append("ERR " + err.code)
            continue
        if not command:
            continue
        try:
            stop, lines = dispatch(engine, command, args)
            output.extend(lines)
        except (LexError, DomainError, search.SearchError) as err:
            output.append("ERR " + err.code)
    return output


def main():
    """Read all stdin lines, run the protocol and flush the output."""
    raw_lines = sys.stdin.read().splitlines()
    output = run(raw_lines)
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
