"""Festival Planner stdin-to-stdout command loop."""
import sys

from domain import DomainError, MAX_ARTISTS
from journal import JournalLog
from lexer import LexError, parse_line, reject_unknown
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Repository
from search import evaluate_leaderboard, evaluate_lineup


def handle_report(repository, journal, parsed):
    """Validate report arguments, then delegate to a focused formatter."""
    mode = (parsed.get("mode") or "summary").lower()
    if mode == "summary":
        reject_unknown(parsed, {"mode"})
        return MetricsCalculator(repository).summary()
    if mode == "lineup":
        reject_unknown(parsed, {"mode", "genre", "sort", "limit"})
        return evaluate_lineup(repository, parsed)
    if mode == "leaderboard":
        reject_unknown(parsed, {"mode", "limit"})
        return evaluate_leaderboard(repository, parsed)
    if mode == "journal":
        reject_unknown(parsed, {"mode", "limit"})
        limit = parsed.integer("limit", 1, 50) if parsed.has("limit") else 10
        return journal.entry_lines(limit)
    raise LexError("ARG")


def dispatch(engine, repository, journal, parsed):
    command = parsed.command
    if command == "INIT":
        return engine.init(parsed)
    if command == "BOOK":
        return engine.book(parsed)
    if command == "UPDATE":
        return engine.update(parsed)
    if command == "REMOVE":
        return engine.remove(parsed)
    if command == "RUN":
        return engine.run(parsed)
    if command == "ROLLBACK":
        return engine.rollback(parsed)
    if command == "REPORT":
        if not repository.initialized:
            raise DomainError("STATE")
        return handle_report(repository, journal, parsed)
    raise LexError("COMMAND")


def main():
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            parsed = parse_line(raw)
            if parsed.command in {"EXIT", "QUIT"}:
                break
            for line in dispatch(engine, repository, journal, parsed):
                print(line)
        except (LexError, DomainError) as exc:
            print(f"ERR {exc.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
