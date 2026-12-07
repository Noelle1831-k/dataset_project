"""Table-driven standard-input to standard-output protocol loop."""
import sys

from journal import JournalLog
from lexer import tokenize
from metrics import report_lines
from ops import OperationEngine
from registry import Registry
from search import filter_tracks, leaderboard

MUTATIONS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK"}
READERS = {"FILTER", "LEADERBOARD", "REPORT"}
EXITS = {"EXIT", "QUIT"}


def dispatch(command, pairs, engine, registry, journal):
    """Route a parsed command to its owning module."""
    if command in MUTATIONS:
        return engine.execute(command, pairs)
    if command == "FILTER":
        return filter_tracks(registry, pairs)
    if command == "LEADERBOARD":
        return leaderboard(registry, pairs)
    if command == "REPORT":
        if pairs:
            return None, "EXTRA_ARG"
        return report_lines(registry, journal), None
    return None, "UNKNOWN_CMD"


def main():
    """Run the line protocol until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        if not raw.strip():
            continue
        parsed, error = tokenize(raw)
        if error is not None:
            print(f"ERR {error}")
            continue
        command, pairs = parsed
        if command in EXITS:
            if pairs:
                print("ERR EXTRA_ARG")
                continue
            break
        lines, error = dispatch(command, pairs, engine, registry, journal)
        if error is not None:
            print(f"ERR {error}")
            continue
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
