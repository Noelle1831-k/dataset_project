"""stdin/stdout command router for the playlist engine."""
import sys

from domain import DomainError
from journal import JournalLog
from lexer import LexError, tokenize
from metrics import calculate
from ops import OperationEngine
from registry import Registry
from search import playlist, run_filter


def dispatch(command, fields, engine, registry):
    """Execute one command and return output lines plus a stop flag."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise LexError("SYNTAX")
        return [], True
    if command == "REGISTER":
        return [engine.register(fields)], False
    if command == "UPDATE":
        return [engine.update(fields)], False
    if command == "REMOVE":
        return [engine.remove(fields)], False
    if command == "ROLLBACK":
        return [engine.rollback(fields)], False
    if command == "FILTER":
        return run_filter(registry, fields), False
    if command == "PLAYLIST":
        return playlist(registry, fields), False
    if command == "REPORT":
        return [calculate(registry, fields)], False
    raise LexError("UNKNOWN_COMMAND")


def run(lines):
    """Consume a line iterable, preserving state across recoverable errors."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        if not raw.strip():
            continue
        try:
            command, fields = tokenize(raw)
            output, stop = dispatch(command, fields, engine, registry)
            for line in output:
                print(line)
            if stop:
                break
        except (LexError, DomainError) as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


def main():
    """CLI entry point; EOF is a successful shutdown."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
