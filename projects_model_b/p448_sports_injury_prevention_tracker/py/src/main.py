"""Protocol router and stdin/stdout session loop."""
import sys
from journal import make_journal
from lexer import as_int, as_sport, parse_line
from ops import OperationEngine
from registry import Repository
from search import filter_episodes, leaderboard

MUTATING = {"REGISTER", "LOG", "UPDATE"}


def dispatch(command, args, repository, engine):
    """Route one parsed command to its implementation."""
    if command == "REGISTER":
        sport, err = as_sport(args)
        if err is not None:
            return False, ["ERR " + err]
        return engine.register(args, sport)
    if command == "LOG":
        return engine.log(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "PLAN":
        return engine.plan(args)
    if command == "FILTER":
        return filter_episodes(repository, args)
    if command == "LEADERBOARD":
        return leaderboard(repository, args)
    return False, ["ERR UNKNOWN_CMD"]


def run():
    """Read protocol lines until EOF or an explicit exit command."""
    repository = Repository()
    journal = make_journal(repository)
    engine = OperationEngine(repository)
    for raw in sys.stdin:
        command, args, err = parse_line(raw)
        if command == "BLANK":
            continue
        if err is not None:
            print("ERR " + err)
            continue
        if command in {"EXIT", "QUIT"}:
            if args:
                print("ERR BAD_ARG")
                continue
            return 0
        if command == "ROLLBACK":
            steps, bad = as_int(args, "steps", 1, 100)
            if bad is not None:
                print("ERR " + bad)
                continue
            if len(args) != 1:
                print("ERR BAD_ARG")
                continue
            count, failure = journal.rollback(steps)
            if failure is not None:
                print("ERR " + failure)
            else:
                print("OK ROLLBACK reverted=" + str(count) +
                      " remaining=" + str(journal.depth()))
            continue
        before = repository.snapshot() if command in MUTATING else None
        ok, lines = dispatch(command, args, repository, engine)
        for line in lines:
            print(line)
        if ok and command in MUTATING:
            journal.record(before, command)
    return 0


if __name__ == "__main__":
    sys.exit(run())
