"""Table-driven stdin/stdout router for the pattern engine."""
import sys
from journal import JournalLog
from lexer import LexError, parse_fields, tokenize
from metrics import render_item, report_lines
from ops import OperationEngine
from registry import Registry
from search import leaderboard, select_patterns


def dispatch(command, fields, registry, engine):
    """Route one decoded command to its domain handler."""
    mutate = {"DEFINE": engine.define, "UPDATE": engine.update,
              "REMOVE": engine.remove, "ROLLBACK": engine.rollback}
    if command in mutate:
        return mutate[command](fields)
    if command == "FILTER":
        matches, limit = select_patterns(registry, fields)
        return [f"FILTER count={len(matches)}"] + [render_item(p) for p in matches[:limit]]
    if command == "LEADERBOARD":
        ranked = leaderboard(registry, fields)
        lines = [f"LEADERBOARD count={len(ranked)}"]
        for position, pattern in enumerate(ranked, 1):
            lines.append(f"RANK pos={position} id={pattern.pid} score={pattern.score}")
        return lines
    if command == "REPORT":
        if fields:
            raise LexError("ERR_ARG")
        return report_lines(registry.all())
    raise LexError("ERR_SYNTAX")


def run():
    """Process every stdin line, recovering from each protocol error."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, tokens = tokenize(raw)
            if command in ("EXIT", "QUIT"):
                if tokens:
                    raise LexError("ERR_SYNTAX")
                return 0
            fields = parse_fields(tokens)
            for line in dispatch(command, fields, registry, engine):
                print(line)
        except LexError as error:
            print(f"ERR {error.code[4:]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
