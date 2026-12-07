"""Command router and stdin-to-stdout protocol loop."""
import sys

from domain import DomainError, render_workspace
from journal import JournalLog
from lexer import LexError, ensure_arity, parse_int, parse_key_values, tokenize, valid_identifier
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import filter_workspaces, leaderboard, validate_criteria


def parse_filter(fields):
    """Decode filter fields while preserving one canonical error code."""
    if "zone" in fields and not valid_identifier(fields["zone"]):
        raise LexError("BAD_ID")
    try:
        return validate_criteria(fields)
    except ValueError as exc:
        raise LexError(str(exc)) from exc


def handle(line, registry, engine):
    """Execute one non-empty protocol line; return (lines, stop)."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0]
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        ensure_arity(args, 0, 0)
        return [], True
    if command == "REGISTER":
        ensure_arity(args, 4, 4)
        workspace = engine.register(args[0], args[1], args[2], args[3])
        return ["OK REGISTER " + render_workspace(workspace)], False
    if command == "UPDATE":
        ensure_arity(args, 2, 5)
        if not valid_identifier(args[0]):
            raise LexError("BAD_ID")
        fields = parse_key_values(args[1:])
        workspace = engine.update(args[0], fields)
        return ["OK UPDATE " + render_workspace(workspace)], False
    if command == "REMOVE":
        ensure_arity(args, 1, 1)
        if not valid_identifier(args[0]):
            raise LexError("BAD_ID")
        old = engine.remove(args[0])
        return [f"OK REMOVE id={old.wid} seats={old.seats} occupied={old.occupied}"], False
    if command == "ROLLBACK":
        ensure_arity(args, 0, 1)
        steps = 1 if not args else parse_int(args[0], 1, 1000)
        done = engine.rollback(steps)
        return [f"OK ROLLBACK steps={done} remaining={engine.journal.remaining()}"], False
    if command == "FILTER":
        ensure_arity(args, 0, 5)
        criteria = parse_filter(parse_key_values(args))
        selected = filter_workspaces(registry.ordered(), criteria)
        lines = [f"OK FILTER count={len(selected)}"]
        lines.extend(render_workspace(workspace) for workspace in selected)
        return lines, False
    if command == "REPORT":
        ensure_arity(args, 0, 0)
        if len(registry) == 0:
            raise DomainError("EMPTY")
        calculator = MetricsCalculator(registry.ordered())
        return [calculator.render_report(registry.totals())], False
    if command == "LEADERBOARD":
        ensure_arity(args, 0, 1)
        limit = 3 if not args else parse_int(args[0], 1, 100)
        if len(registry) == 0:
            raise DomainError("EMPTY")
        top = leaderboard(registry.ordered(), limit)
        lines = [f"OK LEADERBOARD count={len(top)}"]
        for rank, workspace in enumerate(top, 1):
            lines.append(
                f"RANK rank={rank} id={workspace.wid} "
                f"utilization_bps={workspace.utilization_bps()}"
            )
        return lines, False
    raise LexError("UNKNOWN_COMMAND")


def main():
    """Process lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        try:
            lines, stop = handle(raw, registry, engine)
        except (LexError, DomainError, ValueError) as exc:
            code = getattr(exc, "code", None) or str(exc) or "SYNTAX"
            print(f"ERR {code}")
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
