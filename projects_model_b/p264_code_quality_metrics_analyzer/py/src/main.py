"""Command router and stdin-to-stdout loop for the quality analyzer."""
import sys

import domain
import metrics
from lexer import ParsedLine, exact_keys, parse_integer, tokenize, valid_id
from journal import JournalLog
from ops import OperationEngine
from registry import Registry
from search import filter_projects, leaderboard


def read_metric(args: dict[str, str], key: str) -> int | None:
    """Decode one metric value, keeping syntax errors distinct from bounds."""
    return parse_integer(args.get(key, ""))


def handle_register(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Validate and construct a project, then delegate the mutation."""
    keys = ("id", "complexity", "duplication", "coverage", "style")
    if not exact_keys(line, keys) or not valid_id(line.args["id"]):
        return ["ERR BAD_ARGS"]
    values = {name: read_metric(line.args, name) for name in domain.FIELDS}
    if any(value is None for value in values):
        return ["ERR BAD_VALUE"]
    if any(not domain.in_bounds(name, values[name]) for name in domain.FIELDS):
        return ["ERR BAD_VALUE"]
    project = domain.build_project(line.args["id"], values)
    outcome = engine.register(project)
    return outcome.lines if outcome.ok else [outcome.code]


def handle_update(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Apply one field update after checking id, field, type, and bounds."""
    if not exact_keys(line, ("id", "field", "value")):
        return ["ERR BAD_ARGS"]
    if not valid_id(line.args["id"]) or line.args["field"] not in domain.FIELDS:
        return ["ERR BAD_ARGS"]
    value = parse_integer(line.args["value"])
    if value is None or not domain.in_bounds(line.args["field"], value):
        return ["ERR BAD_VALUE"]
    outcome = engine.update(line.args["id"], line.args["field"], value)
    return outcome.lines if outcome.ok else [outcome.code]


def handle_remove(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Remove a validated project id."""
    if not exact_keys(line, ("id",)) or not valid_id(line.args["id"]):
        return ["ERR BAD_ARGS"]
    outcome = engine.remove(line.args["id"])
    return outcome.lines if outcome.ok else [outcome.code]


def handle_report(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Emit a detailed report or a not-found code."""
    if not exact_keys(line, ("id",)) or not valid_id(line.args["id"]):
        return ["ERR BAD_ARGS"]
    project = engine.registry.get(line.args["id"])
    return [metrics.report_line(project)] if project is not None else ["ERR NOT_FOUND"]


def handle_filter(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Scan a metric range and report stable ascending-id rows."""
    if not exact_keys(line, ("field", "min", "max")):
        return ["ERR BAD_ARGS"]
    field_name = line.args["field"]
    if field_name not in domain.FIELDS:
        return ["ERR BAD_ARGS"]
    minimum = parse_integer(line.args["min"])
    maximum = parse_integer(line.args["max"])
    if minimum is None or maximum is None or minimum > maximum:
        return ["ERR BAD_VALUE"]
    rows = filter_projects(engine.registry.all(), field_name, minimum, maximum)
    output = [f"FILTER count={len(rows)}"]
    output.extend(metrics.project_line(project) for project in rows)
    return output


def handle_leaderboard(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Rank projects with deterministic tie-breakers."""
    if not exact_keys(line, ("k",)):
        return ["ERR BAD_ARGS"]
    count = parse_integer(line.args["k"])
    if count is None or not 1 <= count <= 1000:
        return ["ERR BAD_VALUE"]
    rows = leaderboard(engine.registry.all(), count)
    output = [f"LEADERBOARD count={len(rows)}"]
    output.extend(metrics.rank_line(index + 1, project) for index, project in enumerate(rows))
    return output


def handle_rollback(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Validate a positive step count and unwind journal snapshots."""
    if not exact_keys(line, ("steps",)):
        return ["ERR BAD_ARGS"]
    steps = parse_integer(line.args["steps"])
    if steps is None or not 1 <= steps <= 1000:
        return ["ERR BAD_VALUE"]
    outcome = engine.rollback(steps)
    return outcome.lines if outcome.ok else [outcome.code]


def route(line: ParsedLine, engine: OperationEngine) -> list[str]:
    """Table-dispatch a parsed line to its command handler."""
    handlers = {
        "REGISTER": handle_register,
        "UPDATE": handle_update,
        "REMOVE": handle_remove,
        "REPORT": handle_report,
        "FILTER": handle_filter,
        "LEADERBOARD": handle_leaderboard,
        "ROLLBACK": handle_rollback,
    }
    handler = handlers.get(line.command)
    return handler(line, engine) if handler is not None else ["ERR UNKNOWN"]


def main() -> int:
    """Consume protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in sys.stdin:
        line = tokenize(raw)
        if line is None:
            continue
        if line.command in ("EXIT", "QUIT"):
            break
        if line.error:
            print(line.error)
            continue
        for output in route(line, engine):
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
