"""stdin-to-stdout command loop and application composition root."""
import sys
from typing import Iterable, Optional, TextIO

from domain import ERR_ARG
from journal import JournalLog
from lexer import ParsedLine, parse_line
from ops import OperationEngine
from registry import Registry


def create_engine() -> OperationEngine:
    """Build the registry, bounded journal, and operation dispatcher."""
    registry = Registry()
    journal = JournalLog(registry)
    return OperationEngine(registry, journal)


def dispatch(engine: OperationEngine, parsed: ParsedLine) -> Optional[bool]:
    """Run one command; return True only for a clean interactive exit."""
    if parsed.command in ("EXIT", "QUIT"):
        if parsed.fields:
            print(ERR_ARG)
            return False
        return True
    for line in engine.handle(parsed):
        print(line)
    return False


def run(stream: Optional[TextIO] = None) -> int:
    """Consume lines until EOF or an explicit exit command."""
    source: Iterable[str] = sys.stdin if stream is None else stream
    engine = create_engine()
    for raw in source:
        line = raw.strip()
        if not line:
            continue
        parsed, error = parse_line(line)
        if error is not None:
            print(error)
            continue
        if parsed is None:
            continue
        if dispatch(engine, parsed):
            break
    return 0


def main() -> int:
    """CLI entry point."""
    return run()


if __name__ == "__main__":
    raise SystemExit(main())
