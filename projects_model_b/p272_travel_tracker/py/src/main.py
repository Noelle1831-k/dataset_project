"""Travel Tracker stdin/stdout command loop."""
import sys
from lexer import parse_line
from registry import TripRegistry
from journal import JournalLog
from ops import OperationEngine
from search import filter_trips, leaderboard
from metrics import compute_report, render_rank, render_row


def dispatch(engine, command):
    """Route one parsed command; return (output_lines, should_stop)."""
    name = command.name
    if name in ("EXIT", "QUIT"):
        return ["BYE"], True
    if name == "ADD":
        result = engine.add(command.fields)
        return (result["lines"] if result["ok"] else ["ERR " + result["code"]]), False
    if name == "UPDATE":
        result = engine.update(command.fields)
        return (result["lines"] if result["ok"] else ["ERR " + result["code"]]), False
    if name == "REMOVE":
        result = engine.remove(command.fields)
        return (result["lines"] if result["ok"] else ["ERR " + result["code"]]), False
    if name == "ROLLBACK":
        result = engine.rollback(command.fields)
        return (result["lines"] if result["ok"] else ["ERR " + result["code"]]), False
    if name == "FILTER":
        rows, error = filter_trips(engine.registry.items(), command.fields)
        if error:
            return ["ERR " + error], False
        return ["FILTER count=%d" % len(rows)] + [render_row(trip) for trip in rows], False
    if name == "LEADERBOARD":
        metric, rows, error = leaderboard(engine.registry.items(), command.fields)
        if error:
            return ["ERR " + error], False
        lines = ["LEADERBOARD key=%s count=%d" % (metric, len(rows))]
        lines += [render_rank(index + 1, trip, metric) for index, trip in enumerate(rows)]
        return lines, False
    if name == "REPORT":
        line, error = compute_report(engine.registry.items(), command.fields)
        return (["ERR " + error] if error else [line]), False
    return ["ERR BAD_CMD"], False


def run():
    """Read the whole deterministic session, emitting one response per command."""
    registry = TripRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin.read().splitlines():
        try:
            command = parse_line(raw)
        except Exception:
            print("ERR SYNTAX")
            continue
        if command is None:
            continue
        if command.error:
            print("ERR " + command.error)
            continue
        lines, stop = dispatch(engine, command)
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    run()
