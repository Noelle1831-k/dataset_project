"""League Ruler stdin-to-stdout command router."""

import sys

from domain import MAX_STEPS, MAX_TEAMS, MAX_RATING
from journal import JournalLog
from lexer import LexFailure, ensure_keys, fail, parse_command, require_ident, require_int
from metrics import league_report, team_report
from ops import OperationEngine
from registry import Registry
from search import filter_teams, leaderboard


def emit(output):
    """Write one string or a sequence of lines to stdout."""
    if isinstance(output, list):
        for line in output:
            print(line)
    else:
        print(output)


def run_mutation(journal, registry, handler, params):
    """Attempt a mutation with pre-state captured for rollback."""
    snapshot = journal.capture(registry)
    output = handler(params)
    journal.commit(snapshot)
    return output


def route(command, params, registry, engine, journal):
    """Handle one parsed command and return (output, should_stop)."""
    if command in ("EXIT", "QUIT"):
        ensure_keys(params, ())
        return None, True
    if command == "REGISTER":
        return run_mutation(journal, registry, engine.register, params), False
    if command == "CONTRACT":
        return run_mutation(journal, registry, engine.contract, params), False
    if command == "PLAY":
        return run_mutation(journal, registry, engine.play, params), False
    if command == "ROLLBACK":
        ensure_keys(params, ("steps",))
        steps = require_int(params, "steps", 1, MAX_STEPS)
        return journal.rollback(registry, steps), False
    if command == "FILTER":
        ensure_keys(params, ("min_points", "max_budget"))
        min_points = require_int(params, "min_points", 0, 1000)
        max_budget = require_int(params, "max_budget", 0, 5000000)
        return filter_teams(registry, min_points, max_budget), False
    if command == "LEADERBOARD":
        ensure_keys(params, ("limit",))
        limit = require_int(params, "limit", 1, MAX_TEAMS)
        return leaderboard(registry, limit), False
    if command == "REPORT":
        if not params:
            return league_report(registry), False
        if set(params) != {"id"}:
            fail("SYNTAX", "report arguments")
        team_id = require_ident(params, "id", 8)
        return team_report(registry, team_id), False
    fail("SYNTAX", "unknown command")


def run():
    """Read commands until EOF or an explicit EXIT."""
    registry = Registry()
    engine = OperationEngine(registry)
    journal = JournalLog()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        if not line.strip():
            continue
        try:
            command, params = parse_command(line)
            output, should_stop = route(command, params, registry, engine, journal)
        except LexFailure as exc:
            print("ERR " + exc.code)
            continue
        if output is not None:
            emit(output)
        if should_stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
