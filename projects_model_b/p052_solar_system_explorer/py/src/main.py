"""CLI router and stdin-driven mission loop."""
import sys

from lexer import ParseError, allow_only, int_arg, mission_id, text_arg, tokenize
from metrics import render_mission, render_rank, render_summary, summarize
from ops import OpError, OperationEngine
from registry import Registry
from search import filter_missions, rank_missions
from journal import Journal
from domain import BODIES


def handle_report(engine, options):
    """Inspect one mission or emit a filtered aggregate leaderboard."""
    allow_only(options, {"id", "sort", "order", "top", "body"})
    sort_key = text_arg({"sort": options.get("sort", "SCIENCE")}, "sort",
                        {"SCIENCE", "FUEL", "HULL", "ID"}, maximum=7)
    order = text_arg({"order": options.get("order", "DESC")}, "order",
                     {"ASC", "DESC"}, maximum=4)
    top = int_arg(options, "top", 1, 50, default=3)
    body = text_arg(options, "body", BODIES, maximum=10) if "body" in options else None
    if "id" in options:
        mission = engine.registry.get(mission_id(options))
        if mission is None:
            raise OpError("NOT_FOUND")
        return [render_mission(mission)]
    selected = filter_missions(engine.registry.all(), body)
    lines = [render_summary(summarize(selected))]
    ranked = rank_missions(selected, sort_key, order == "DESC", top)
    for place, mission in enumerate(ranked, 1):
        lines.append(render_rank(place, mission))
    return lines


def dispatch(command, options, engine):
    """Route a parsed command, returning output lines or None to stop."""
    if command in ("EXIT", "QUIT"):
        allow_only(options, set())
        return None
    if command == "INIT":
        return engine.init(options)
    if command == "MOVE":
        return engine.move(options)
    if command == "SCAN":
        return engine.scan(options)
    if command == "UPGRADE":
        return engine.upgrade(options)
    if command == "REPORT":
        return handle_report(engine, options)
    if command == "ROLLBACK":
        allow_only(options, {"n"})
        steps = int_arg(options, "n", 1, 100)
        if not engine.journal.can_rollback(steps):
            raise OpError("ROLLBACK")
        if not engine.journal.rollback(engine.registry, steps):
            raise OpError("ROLLBACK")
        return [f"OK ROLLBACK n={steps} depth={engine.journal.depth()} missions={engine.registry.count()}"]
    raise ParseError("SYNTAX")


def main():
    """Consume stdin until EOF or EXIT with graceful per-line errors."""
    engine = OperationEngine(Registry(), Journal())
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, options = tokenize(raw)
            if not command:
                continue
            result = dispatch(command, options, engine)
            if result is None:
                return 0
            for line in result:
                print(line)
        except (ParseError, OpError) as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR STATE")
    return 0


if __name__ == "__main__":
    sys.exit(main())
