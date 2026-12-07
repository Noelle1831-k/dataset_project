"""Command router and stdin-to-stdout protocol loop."""
import sys
from lexer import CliError, decode_fields
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import filter_routes, rank_routes
from metrics import calculate_report, format_report

def execute(command, tokens, registry, journal, engine):
    """Dispatch one parsed command and return its output line."""
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "UPDATE":
        return engine.update(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    if command == "FILTER":
        return filter_routes(registry, tokens)
    if command == "RANK":
        return rank_routes(registry, tokens)
    if command == "REPORT":
        decode_fields(tokens, (), ())
        return format_report(calculate_report(registry, journal))
    raise CliError("ERR_SYNTAX")

def main():
    """Run the protocol until EOF or an explicit exit token."""
    registry = Registry()
    journal = JournalLog(registry)
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        parts = line.strip().split()
        if not parts:
            continue
        command = parts[0].upper()
        if command in ("EXIT", "QUIT"):
            break
        try:
            print(execute(command, parts[1:], registry, journal, engine))
        except CliError as exc:
            message = exc.code[4:] if exc.code.startswith("ERR_") else exc.code
            print("ERR " + message)
        except Exception:
            print("ERR SYNTAX")
    return 0

if __name__ == "__main__":
    sys.exit(main())
