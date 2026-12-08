"""Table-driven stdin/stdout command router for the score keeper."""

import sys

from journal import JournalLog
from lexer import tokenize
from metrics import calculate, render_report
from ops import OperationEngine
from registry import Repository
from search import run_filter, run_leaderboard


def route(command, args, engine):
    """Dispatch one tokenized command and return output plus stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            return ["ERR SYNTAX"], False
        return [], True
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return run_filter(engine.repository, args), False
    if command == "LEADERBOARD":
        return run_leaderboard(engine.repository, args), False
    if command == "REPORT":
        if args:
            return ["ERR ARG"], False
        teams = engine.repository.all_teams()
        stats = calculate(teams, engine.journal.history())
        return render_report(stats), False
    return ["ERR SYNTAX"], False


def run_stream(text):
    """Process all lines, collecting output until EOF or an exit command."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    output = []
    for line in text.splitlines():
        if not line.strip():
            continue
        command, args, error = tokenize(line)
        if error is not None:
            output.append("ERR " + error)
            continue
        lines, stop = route(command, args, engine)
        output.extend(lines)
        if stop:
            break
    return output


def main():
    """Read the entire deterministic protocol stream and print results."""
    result = run_stream(sys.stdin.read())
    if result:
        print("\n".join(result))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
