"""Table-driven stdin/stdout command router for Fantasy Town Builder."""

import sys

import lexer
import domain
from registry import BuildingRegistry
from journal import JournalLog
from ops import OperationEngine
from search import SearchEngine
from metrics import MetricsCalculator

ARGS = {
    "INIT": {"gold", "mana", "wood", "pop", "happy"},
    "BUILD": {"id", "type", "x", "y", "tier"},
    "UPGRADE": {"id"},
    "DEMOLISH": {"id"},
    "STEP": {"n"},
    "UNDO": {"n"},
}
REPORT_ARGS = {
    "summary": set(),
    "inspect": {"id"},
    "list": {"type", "tier", "sort", "order", "limit"},
    "leaderboard": {"limit"},
    "stats": set(),
}


def route_report(pairs, search, metrics, state, registry):
    """Dispatch the five report tables with mode-specific argument checks."""
    mode = pairs.get("mode", "summary").lower()
    if mode not in REPORT_ARGS:
        return ["ERR BAD_MODE mode=" + mode]
    allowed = REPORT_ARGS[mode] | {"mode"}
    error = lexer.reject_extra(pairs, allowed)
    if error:
        return [error]
    if mode == "summary":
        return [metrics.summary(state)]
    if mode == "stats":
        return [metrics.statistics(registry.items())]
    if mode == "inspect":
        raw_id, error = lexer.require(pairs, "id")
        identifier = lexer.decode_id(raw_id)
        if error or identifier is None:
            return [error or "ERR BAD_VALUE"]
        item = registry.find(identifier)
        return [metrics.inspect(item)] if item else ["ERR NOT_FOUND id=" + identifier]
    limit = lexer.decode_int(pairs.get("limit", "5" if mode == "leaderboard" else "50"))
    if limit is None or not 1 <= limit <= 100:
        return ["ERR BAD_VALUE"]
    if mode == "leaderboard":
        rows = search.leaderboard(limit)
        lines = [metrics.rank_row(index + 1, item) for index, item in enumerate(rows)]
        return lines + ["COUNT n=%d" % len(rows)]
    kind = pairs.get("type", "all").lower()
    if kind != "all" and lexer.decode_type(kind) is None:
        return ["ERR BAD_VALUE"]
    tier = lexer.decode_int(pairs.get("tier", "0"))
    if tier is None or not 0 <= tier <= domain.MAX_TIER:
        return ["ERR BAD_VALUE"]
    sort_key = pairs.get("sort", "value").lower()
    order = pairs.get("order", "desc").lower()
    if sort_key not in ("id", "tier", "value") or order not in ("asc", "desc"):
        return ["ERR BAD_VALUE"]
    rows = search.filtered(kind, tier)
    rows = search.ordered(rows, sort_key, order == "desc")[:limit]
    lines = [metrics.list_row(index + 1, item) for index, item in enumerate(rows)]
    return lines + ["COUNT n=%d" % len(rows)]


def dispatch(command, pairs, engine, search, metrics):
    """Execute one command and return printable output lines."""
    if command != "REPORT":
        error = lexer.reject_extra(pairs, ARGS.get(command, set()))
        if error:
            return [error]
    if command == "INIT":
        return engine.reset(pairs)
    if command == "BUILD":
        return engine.build(pairs)
    if command == "UPGRADE":
        return engine.upgrade(pairs)
    if command == "DEMOLISH":
        return engine.demolish(pairs)
    if command == "STEP":
        return engine.step(pairs)
    if command == "UNDO":
        return engine.undo(pairs)
    return route_report(pairs, search, metrics, engine.state, engine.registry)


def run(stdin):
    """Read protocol lines until EOF or an explicit exit sentinel."""
    registry = BuildingRegistry()
    engine = OperationEngine(registry, JournalLog())
    search = SearchEngine(registry)
    metrics = MetricsCalculator(registry)
    for raw in stdin:
        command, tokens = lexer.split_line(raw)
        if command is None:
            continue
        if command in ("EXIT", "QUIT"):
            return 0
        pairs, error = lexer.decode_pairs(tokens)
        if error:
            print(error)
            continue
        if command not in ARGS and command != "REPORT":
            print("ERR UNKNOWN_CMD")
            continue
        if not engine.state and command != "INIT":
            print("ERR NOT_INITIALIZED")
            continue
        for line in dispatch(command, pairs, engine, search, metrics):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
