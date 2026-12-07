"""Command router and stdin-to-stdout loop for the art studio ledger."""
import sys
from domain import DomainError
from journal import JournalLog
from metrics import format_asset, report
from ops import OperationEngine
from registry import Registry
from search import filtered, leaderboard
from lexer import parse_line

KNOWN = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "INSPECT"}


def dispatch(command, fields, engine):
    """Execute one command and return output lines."""
    if command == "REGISTER":
        return engine.register(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "INSPECT":
        return [format_asset(engine.inspect(fields))]
    if command == "FILTER":
        return filtered(engine.registry, fields)
    if command == "LEADERBOARD":
        return leaderboard(engine.registry, fields)
    if command == "REPORT":
        if fields:
            raise DomainError("BAD_ARG")
        return [report(engine.registry)]
    raise DomainError("UNKNOWN_COMMAND")


def run(lines):
    """Consume protocol lines, recovering per line and stopping on EXIT."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    output = []
    for raw in lines:
        parsed = parse_line(raw)
        if parsed is None:
            if raw.strip():
                output.append("ERR SYNTAX")
            continue
        command, fields = parsed
        if command in ("EXIT", "QUIT"):
            break
        if command not in KNOWN:
            output.append("ERR UNKNOWN_COMMAND")
            continue
        try:
            output.extend(dispatch(command, fields, engine))
        except DomainError as error:
            output.append(f"ERR {error.code}")
        except (ValueError, TypeError):
            output.append("ERR BAD_ARG")
    return output


def main():
    """Read the whole stream and emit one newline-terminated record per line."""
    text = sys.stdin.read()
    result = run(text.splitlines())
    if result:
        sys.stdout.write("\n".join(result) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
