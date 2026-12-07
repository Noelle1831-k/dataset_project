"""Table-driven stdin->stdout router for the Skill Level Analyzer."""

import sys

from journal import JournalLog
from lexer import parse_line
from metrics import report
from ops import OperationEngine
from registry import SkillRegistry
from search import leaderboard, query


def route(engine, registry, line):
    """Return (output lines, should_stop) for one parsed input line."""
    parsed = parse_line(line)
    if parsed is None:
        return [], False
    if parsed.error is not None:
        return [f"ERR {parsed.error}"], False
    command = parsed.command
    if command in ("EXIT", "QUIT"):
        if parsed.values:
            return ["ERR ARG"], False
        return [], True
    if command == "REGISTER":
        return engine.register(parsed.values), False
    if command == "UPDATE":
        return engine.update(parsed.values), False
    if command == "REMOVE":
        return engine.remove(parsed.values), False
    if command == "ROLLBACK":
        return engine.rollback(parsed.values), False
    if command == "QUERY":
        return query(registry, parsed.values), False
    if command == "LEADERBOARD":
        return leaderboard(registry, parsed.values), False
    if command == "REPORT":
        if parsed.values:
            return ["ERR ARG"], False
        return report(registry), False
    return ["ERR UNKNOWN"], False


def run():
    """Consume stdin until EOF or an explicit quit token."""
    registry = SkillRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in sys.stdin:
        lines, stop = route(engine, registry, line)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
