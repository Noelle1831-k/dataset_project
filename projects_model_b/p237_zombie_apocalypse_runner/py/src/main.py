"""Command table router and the stdin -> stdout simulation loop."""
import sys

from journal import JournalLog
from lexer import decode_command
from metrics import render_filter, render_inspect, render_report, summarize
from ops import OperationEngine
from registry import RunnerRegistry
from search import filter_runners, leaderboard

REPORT_DEFAULT_TOP = 5


def dispatch(engine, command, args):
    """Route one decoded command to an engine call or read-only renderer."""
    if command == "DEPLOY":
        return engine.deploy(args["runner"], args["class"], args["pace"], args["health"])
    if command == "TICK":
        return engine.tick(args["n"])
    if command == "RESTOCK":
        return engine.restock(args["runner"], args["units"])
    if command == "ENGAGE":
        return engine.engage(args["runner"], args["zombies"])
    if command == "ROLLBACK":
        return engine.rollback(args["steps"])
    if command == "FILTER":
        hits = filter_runners(engine.registry.all(), args)
        return None, render_filter(hits)
    if command == "REPORT":
        top = args.get("top", REPORT_DEFAULT_TOP)
        runners = engine.registry.all()
        return None, render_report(summarize(runners), leaderboard(runners, top))
    if command == "INSPECT":
        runner = engine.registry.get(args["runner"])
        if runner is None:
            return "NOT_FOUND", None
        return None, [render_inspect(runner)]
    return "UNKNOWN_COMMAND", None


def run(lines_source):
    """Consume an iterable of raw lines and emit deterministic protocol output."""
    registry = RunnerRegistry()
    engine = OperationEngine(registry, JournalLog())
    for raw in lines_source:
        line = raw.strip()
        if not line:
            continue
        command, args, err = decode_command(line)
        if err is not None:
            print("ERR " + err)
            continue
        if command in ("EXIT", "QUIT"):
            break
        err, output = dispatch(engine, command, args)
        if err is not None:
            print("ERR " + err)
            continue
        for item in output:
            print(item)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
