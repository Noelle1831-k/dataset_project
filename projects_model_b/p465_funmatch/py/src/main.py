"""stdin/stdout command router and resilient line-protocol execution loop."""

import sys
from lexer import LexError, tokenize
from registry import Repository
from journal import JournalLog
from ops import OperationEngine
import search


def dispatch(command, fields, engine, repository, journal):
    """Route one parsed command to its owning module or raise an error."""
    if command == "REGISTER":
        return engine.register(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "PLAY":
        return engine.play(fields)
    if command == "ROLLBACK":
        return journal.handle(fields, repository)
    if command == "FILTER":
        return search.handle_filter(fields, repository)
    if command == "LEADERBOARD":
        return search.handle_leaderboard(fields, repository)
    raise LexError("SYNTAX")


def run(stdin):
    """Execute commands until EOF or a bare EXIT/QUIT and return success."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw_line in stdin:
        try:
            parsed = tokenize(raw_line)
            if parsed is None:
                continue
            command, fields = parsed
            if command in ("EXIT", "QUIT"):
                if fields:
                    raise LexError("ARG")
                break
            output = dispatch(command, fields, engine, repository, journal)
            if output:
                print(output)
        except LexError as error:
            print(f"ERR {error.code}")
    return 0


def main():
    """CLI entrypoint for the FunMatch engine."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
