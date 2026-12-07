"""Command router and the stdin -> stdout line protocol loop."""

import sys

from lexer import CliError, check_keys, int_field, parse_fields, tokenize
from registry import Repository
from journal import JournalLog
from ops import OperationEngine
import search
import metrics


def dispatch(verb, fields, repo, engine, journal):
    """Route one verb to its handler and return the output lines."""
    if verb == "REGISTER":
        return engine.register(fields)
    if verb == "ADD":
        return engine.add_task(fields)
    if verb == "ASSIGN":
        return engine.assign(fields)
    if verb == "AUTO":
        return engine.auto_schedule(fields)
    if verb == "PROGRESS":
        return engine.progress(fields)
    if verb == "REMOVE":
        return engine.remove(fields)
    if verb == "FILTER":
        return search.filter_tasks(fields, repo)
    if verb == "REPORT":
        check_keys(fields, set())
        return metrics.report(repo)
    if verb == "ROLLBACK":
        check_keys(fields, {"n"})
        requested = int_field(fields, "n", 0, 1000)
        undone = journal.rollback(requested)
        return ["OK ROLLBACK undone=%d depth=%d" % (undone, journal.depth())]
    raise CliError("UNKNOWN_CMD")


def run(stream):
    """Consume protocol lines until EOF or an explicit exit verb."""
    repo = Repository()
    journal = JournalLog(repo)
    engine = OperationEngine(repo, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        verb = tokens[0].upper()
        if verb in ("EXIT", "QUIT"):
            return 0
        try:
            fields = parse_fields(tokens[1:])
            lines = dispatch(verb, fields, repo, engine, journal)
        except CliError as error:
            print("ERR %s" % error.code)
            continue
        for out in lines:
            print(out)
    return 0


def main():
    """Entry point: always exits zero, including on protocol errors."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
