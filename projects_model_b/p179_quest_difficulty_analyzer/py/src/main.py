"""Command router and stdin-to-stdout loop for the quest analyzer."""

import sys
from typing import List, Tuple

from lexer import bounded_int, read_command
from metrics import format_report, summarize
from ops import OperationEngine
from search import leaderboard

STOP = "STOP"
engine = OperationEngine()


def fail(code: str) -> str:
    """Format an error without leaking an exception or partial state."""
    return f"ERR {code}"


def total_line(command: str, qid: str) -> str:
    """Render a mutation acknowledgement with the current repository size."""
    return f"OK {command} id={qid} total={engine.registry.count()}"


def handle_leaderboard(fields: List[str]) -> List[str]:
    """Validate top-K input and render a header followed by ranked rows."""
    if len(fields) != 1:
        return [fail("SYNTAX")]
    limit = bounded_int(fields[0], 1, 100)
    if limit is None:
        return [fail("ARG")]
    rows = leaderboard(engine.registry, limit)
    lines = [f"LEADERBOARD count={len(rows)}"]
    for index, quest in enumerate(rows, start=1):
        lines.append(f"ROW rank={index} id={quest.qid} "
                     f"score={quest.score()} tier={quest.tier()}")
    return lines


def dispatch(command: str, fields: List[str]) -> Tuple[List[str], bool]:
    """Route one decoded command to an operation or presentation routine."""
    if command in ("EXIT", "QUIT"):
        return ([fail("ARG")] if fields else []), True
    if command == "REGISTER":
        code, value = engine.register(fields)
        return (["OK REGISTER id=" + fields[0] + f" total={engine.registry.count()}"]
                if code == "OK" else [fail(code)]), False
    if command == "UPDATE":
        code, value = engine.update(fields)
        return (["OK UPDATE id=" + fields[0] + f" total={engine.registry.count()}"]
                if code == "OK" else [fail(code)]), False
    if command == "REMOVE":
        code, value = engine.remove(fields)
        return (["OK REMOVE id=" + fields[0] + f" total={engine.registry.count()}"]
                if code == "OK" else [fail(code)]), False
    if command == "EVAL":
        code, value = engine.evaluate(fields)
        if code != "OK" or value is None:
            return [fail(code)], False
        quest, alert = value
        return ([f"EVAL {quest.qid} score={quest.score()} tier={quest.tier()} "
                 f"advice={quest.advice()} alert={'YES' if alert else 'NO'}"], False)
    if command == "ROLLBACK":
        code, value = engine.rollback(fields)
        if code != "OK":
            return [fail(code)], False
        return ([f"OK ROLLBACK undone={value} quests={engine.registry.count()}"], False)
    if command == "LEADERBOARD":
        return handle_leaderboard(fields), False
    if command == "REPORT":
        if fields:
            return [fail("SYNTAX")], False
        return [format_report(summarize(engine.registry))], False
    return [fail("UNKNOWN")], False


def run() -> int:
    """Consume input lines until EOF or an explicit stop command."""
    for raw in sys.stdin:
        parsed = read_command(raw)
        if parsed is None:
            continue
        lines, should_stop = dispatch(parsed.command, parsed.fields)
        for line in lines:
            print(line)
        if should_stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
