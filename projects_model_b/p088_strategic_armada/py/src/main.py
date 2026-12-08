"""Strategic Armada stdin/stdout command router."""
from __future__ import annotations
import sys
from lexer import InputError, split_command, tokenize
from journal import JournalLog
from metrics import build_report
from ops import OperationEngine
from registry import Registry
from search import apply_filter

def dispatch(engine: OperationEngine, registry: Registry, command: str, args: list[str]) -> list[str]:
    """Route one already-tokenized command to its owning module."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPGRADE":
        return engine.upgrade(args)
    if command == "DEPLOY":
        return engine.deploy(args)
    if command == "ENGAGE":
        return engine.engage(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        return apply_filter(registry, args)
    if command == "REPORT":
        if args:
            raise InputError("SYNTAX")
        return build_report(registry, engine)
    raise InputError("SYNTAX")

def main() -> int:
    """Read protocol lines until EXIT, QUIT, or EOF."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command, args = split_command(tokens)
        if command in ("EXIT", "QUIT"):
            print("BYE")
            break
        try:
            for line in dispatch(engine, registry, command, args):
                print(line)
        except InputError as exc:
            print(f"ERR {exc.code}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
