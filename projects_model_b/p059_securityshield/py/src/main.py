"""SecurityShield stdin-to-stdout command router."""
from __future__ import annotations

import sys

import metrics
import ops
import search
from journal import JournalLog
from lexer import CommandError, tokenize
from registry import Repository

EXIT_WORDS = ("EXIT", "QUIT")


def dispatch(command: str, tokens: list[str], engine: ops.OperationEngine,
             repository: Repository) -> bool:
    """Execute one command; return False when the session should stop."""
    if command in EXIT_WORDS:
        return False
    if command == "REGISTER":
        engine.register(tokens)
    elif command == "UPDATE":
        engine.update(tokens)
    elif command == "REMOVE":
        engine.remove(tokens)
    elif command == "SCAN":
        engine.scan(tokens)
    elif command == "ROLLBACK":
        engine.rollback(tokens)
    elif command == "FILTER":
        search.handle_filter(repository, tokens[1:])
    elif command == "REPORT":
        metrics.handle_report(repository, tokens[1:])
    else:
        raise CommandError("UNKNOWN_COMMAND")
    return True


def main() -> int:
    repository = Repository()
    engine = ops.OperationEngine(repository, JournalLog())
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        try:
            if not dispatch(tokens[0], tokens, engine, repository):
                break
        except CommandError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
