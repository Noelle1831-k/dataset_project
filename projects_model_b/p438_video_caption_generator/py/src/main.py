"""stdin-to-stdout command router for the caption engine."""
import sys

from journal import JournalLog
from lexer import parse_pairs
from metrics import error_line, leaderboard_lines, report_line
from ops import OperationEngine
from registry import VideoRegistry
from search import decode_leaderboard


def dispatch(engine, command, pairs):
    """Route one parsed command; unknown commands fail without exiting."""
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "CAPTION":
        return engine.caption(pairs)
    if command == "REVISE":
        return engine.revise(pairs)
    if command == "REMOVE":
        return engine.remove(pairs)
    if command == "REPORT":
        result = engine.report(pairs)
        if result["ok"]:
            result["line"] = report_line(result["data"])
        return result
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    return {"ok": False, "error": "CMD"}


def run():
    """Consume the line protocol until EOF or an explicit exit verb."""
    registry = VideoRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        parsed = parse_pairs(raw)
        if not parsed.cmd:
            continue
        if parsed.cmd in ("EXIT", "QUIT"):
            break
        if parsed.error:
            print(error_line(parsed.error))
            continue
        if parsed.cmd == "LEADERBOARD":
            selected, _metric, problem = decode_leaderboard(parsed.pairs, registry)
            if problem:
                print(error_line(problem))
            else:
                for line in leaderboard_lines(selected, len(selected)):
                    print(line)
            continue
        result = dispatch(engine, parsed.cmd, parsed.pairs)
        if result["ok"]:
            print(result["line"])
        else:
            print(error_line(result["error"]))
    return 0


if __name__ == "__main__":
    sys.exit(run())
