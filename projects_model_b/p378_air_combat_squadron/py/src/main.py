"""Command router and stdin-to-stdout loop."""
import sys
from journal import JournalLog
from lexer import parse_filter, parse_int, tokenize
from metrics import report_lines
from ops import CommandError, OperationEngine
from registry import Repository
from search import filter_lines, leaderboard_lines


def dispatch(engine, repo, journal, tokens):
    """Route one tokenized command and return printable response lines."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "DEPLOY":
        return engine.deploy(args)
    if command == "ENGAGE":
        return engine.engage(args)
    if command == "SUPPLY":
        return engine.supply(args)
    if command == "FILTER":
        try:
            fields = parse_filter(args)
        except ValueError:
            raise CommandError("ARG")
        return filter_lines(repo.ordered(), fields)
    if command == "LEADERBOARD":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        try:
            limit = parse_int(args[0], 1, 10)
        except ValueError:
            raise CommandError("ARG")
        return leaderboard_lines(repo.ordered(), limit)
    if command == "ROLLBACK":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        try:
            steps = parse_int(args[0], 1, 32)
        except ValueError:
            raise CommandError("ARG")
        state = journal.rollback(repo, steps)
        if state is None:
            raise CommandError("ROLLBACK")
        return [f"OK ROLLBACK steps={steps} units={len(repo.units)} ops={repo.operations}"]
    if command == "REPORT":
        if args:
            raise CommandError("SYNTAX")
        return report_lines(repo)
    raise CommandError("UNKNOWN")


def run():
    """Consume the line protocol until EOF or a quit token."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        try:
            lines = dispatch(engine, repo, journal, tokens)
        except CommandError as error:
            lines = [f"ERR {error.code}"]
        except ValueError:
            lines = ["ERR ARG"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
