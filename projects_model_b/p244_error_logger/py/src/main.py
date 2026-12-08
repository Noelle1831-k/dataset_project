"""stdin-to-stdout command router for the Error Logger engine."""
import sys
from typing import Dict, List, Tuple
from journal import JournalLog
from lexer import ParseError, tokenize, require_keys
from metrics import compute, format_record, format_report
from ops import OperationEngine
from registry import Registry
import search


def handle(command: str, args: Dict[str, str], registry: Registry,
           engine: OperationEngine) -> Tuple[List[str], bool]:
    """Dispatch one tokenized command and return lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        require_keys(args, ())
        return [], True
    if command == "REGISTER":
        return engine.register(args)[1], False
    if command == "UPDATE":
        return engine.update(args)[1], False
    if command == "RESOLVE":
        return engine.resolve(args)[1], False
    if command == "ROLLBACK":
        return engine.rollback(args)[1], False
    if command == "FILTER":
        return search.filter_records(registry, args), False
    if command == "LEADERBOARD":
        return search.leaderboard(registry, args), False
    if command == "REPORT":
        require_keys(args, ())
        return format_report(compute(registry)), False
    if command == "INSPECT":
        require_keys(args, ("id",), ("id",))
        from lexer import decode_name
        error_id = decode_name(args["id"], 16)
        record = registry.get(error_id)
        if record is None:
            return ["ERR NOT_FOUND"], False
        return format_record(record, registry.tick), False
    return ["ERR UNKNOWN"], False


def run(lines: List[str]) -> int:
    """Process complete input lines with per-command error isolation."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        try:
            command, args = tokenize(raw)
            if command is None:
                continue
            output, stop = handle(command, args, registry, engine)
            for line in output:
                print(line)
            if stop:
                break
        except ParseError as error:
            print("ERR %s" % error.code)
    return 0


def main() -> int:
    """Read stdin and always terminate with the protocol exit status."""
    data = sys.stdin.read()
    return run(data.splitlines())


if __name__ == "__main__":
    raise SystemExit(main())
