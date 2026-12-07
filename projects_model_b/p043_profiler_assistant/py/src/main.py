"""stdin/stdout routing loop for the profiler assistant."""

import sys

from domain import build_profile
from journal import JournalLog
from lexer import LexError, parse_request
from metrics import aggregate_lines, profile_lines
from ops import OperationEngine
from registry import Repository
from search import filter_records, leaderboard


def dispatch(request, engine, repository):
    """Route a decoded request to the owning service and return output rows."""
    verb = request.verb
    if verb == "REGISTER":
        return engine.register(request.args)
    if verb == "UPDATE":
        return engine.update(request.args)
    if verb == "REMOVE":
        return engine.remove(request.args)
    if verb == "ROLLBACK":
        return engine.rollback(request.args)
    if verb == "FILTER":
        return filter_records(repository, request.args)
    if verb == "LEADERBOARD":
        return leaderboard(repository, request.args)
    if "id" in request.args:
        record = repository.get(request.args["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        return profile_lines(record, repository)
    return aggregate_lines(repository)


def run():
    """Consume commands until EOF or an explicit exit request."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in sys.stdin:
        try:
            request = parse_request(raw)
            if request is None:
                continue
            if request.verb in ("EXIT", "QUIT"):
                print("OK EXIT")
                return 0
            for line in dispatch(request, engine, repository):
                print(line)
        except LexError as error:
            print("ERR %s" % error.code)
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(run())
