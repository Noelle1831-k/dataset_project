"""MenuExpress command router and stdin-to-stdout protocol loop."""
import sys

from journal import Journal
from lexer import check_schema, parse_int, tokenize
from metrics import report_command
from ops import OperationEngine
from registry import Repository
from search import search_command


def rollback_command(journal, repository, pairs):
    """Validate step count and replay undo records."""
    err = check_schema(pairs, ("n",))
    if err:
        return ["ERR " + err]
    steps, err = parse_int(pairs["n"], 1, 1000)
    if err:
        return ["ERR " + err]
    if journal.depth() == 0:
        return ["ERR EMPTY"]
    applied = journal.rollback(steps, repository)
    return ["OK ROLLBACK applied=%d seq=%d" % (applied, journal.sequence)]


def dispatch(command, pairs, repository, engine, journal):
    """Route one parsed command to its handler table entry."""
    handlers = {
        "REGISTER": engine.register,
        "ADD_DISH": engine.add_dish,
        "BUILD": engine.build,
        "UPDATE": engine.update,
        "SEARCH": lambda args: search_command(repository, args),
        "REPORT": lambda args: report_command(repository, args),
        "ROLLBACK": lambda args: rollback_command(journal, repository, args),
    }
    handler = handlers.get(command)
    if handler is None:
        return ["ERR UNKNOWN"]
    return handler(pairs)


def run(stream):
    """Consume protocol lines until EOF or an explicit exit command."""
    repository = Repository()
    journal = Journal()
    engine = OperationEngine(repository, journal)
    for raw in stream:
        head = raw.strip().split()[0].upper() if raw.strip() else ""
        if head in ("EXIT", "QUIT"):
            break
        command, pairs, err = tokenize(raw)
        if err:
            print("ERR " + err)
            continue
        if command is None:
            continue
        for line in dispatch(command, pairs, repository, engine, journal):
            print(line)


def main():
    """Start the CLI with standard input."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
