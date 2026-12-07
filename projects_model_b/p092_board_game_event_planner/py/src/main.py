"""stdin/stdout command router for the board-game event planner."""
import sys
from lexer import LexError, decode_command, parse_int, parse_word
from metrics import calculate, render_summary
from ops import OperationEngine
from registry import Repository
from search import eligible_games, render_recommendations, render_top, top_sessions
from journal import JournalLog
from domain import DomainError


def _report(engine, fields):
    from lexer import require_fields
    require_fields(fields, ("event",), ("maxcomplexity", "maxminutes"))
    event = engine.repository.event(parse_word(fields["event"]))
    max_complexity = parse_int(fields.get("maxcomplexity", "5"), 1, 5)
    max_minutes = parse_int(fields.get("maxminutes", "600"), 1, 600)
    summary = calculate(event)
    games = eligible_games(engine.repository, event, max_complexity, max_minutes)
    lines = render_summary(event, summary)
    lines.extend(render_recommendations(event.event_id, games))
    lines.extend(render_top(event.event_id, top_sessions(event)))
    return lines


def dispatch(engine, name, fields):
    """Route one decoded command to its stateful service."""
    if name == "EVENT":
        return engine.create_event(fields)
    if name == "GAME":
        return engine.create_game(fields)
    if name == "JOIN":
        return engine.join(fields)
    if name == "PLAN":
        return engine.plan(fields)
    if name == "CANCEL":
        return engine.cancel(fields)
    if name == "REPORT":
        return _report(engine, fields)
    if name == "UNDO":
        return engine.undo(fields)
    raise LexError("UNKNOWN_COMMAND")


def main():
    """Read physical lines until EOF, EXIT or QUIT and keep going on errors."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in sys.stdin:
        tokens = raw.strip().split()
        if not tokens:
            continue
        try:
            name, fields = decode_command(tokens)
            if name in ("EXIT", "QUIT"):
                break
            for line in dispatch(engine, name, fields):
                print(line)
        except (LexError, DomainError) as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
