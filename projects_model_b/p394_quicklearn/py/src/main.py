"""QuickLearn stdin-to-stdout loop and table-style command router."""

import sys
from journal import JournalLog
from lexer import LexError, tokenize
from metrics import build_report
from ops import OperationEngine
from registry import Repository
from search import execute_filter, execute_leaderboard


def dispatch(command, fields, operations, repository):
    """Route one tokenized command to its owning service module."""
    if command == "REGISTER":
        return operations.register(fields)
    if command == "UPDATE":
        return operations.update(fields)
    if command == "REMOVE":
        return operations.remove(fields)
    if command == "ROLLBACK":
        return operations.rollback(fields)
    if command == "FILTER":
        return execute_filter(repository, fields)
    if command == "LEADERBOARD":
        return execute_leaderboard(repository, fields)
    if command == "REPORT":
        return build_report(repository)
    if command in ("EXIT", "QUIT"):
        return [], True
    return ["ERR SYNTAX"], False


def run_stream(stream):
    """Consume protocol lines forever until EOF or a stop command."""
    repository = Repository()
    operations = OperationEngine(repository, JournalLog())
    should_stop = False
    while not should_stop:
        raw = stream.readline()
        if raw == "":
            break
        line = raw.strip()
        if not line:
            continue
        try:
            command, fields = tokenize(line)
            lines, should_stop = dispatch(command, fields, operations, repository)
        except (LexError, ValueError) as error:
            code = error.code if isinstance(error, LexError) else "ARG"
            lines = ["ERR %s" % code]
        for output in lines:
            sys.stdout.write(output + "\n")
    return 0


def main():
    """Run the process with an explicit successful exit status."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
