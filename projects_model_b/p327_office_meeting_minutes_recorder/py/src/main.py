"""Command router and stdin/stdout loop for the minutes recorder."""

import sys
from typing import List, TextIO

from lexer import InputError, decode_command
from metrics import render_report
from ops import OperationEngine
from search import filter_records, leaderboard


def build_engine() -> OperationEngine:
    """Construct a clean stateful engine."""
    return OperationEngine()


def dispatch(engine: OperationEngine, command: str, args: dict) -> List[str]:
    """Route a decoded command to its domain service."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "INSPECT":
        return engine.inspect(args)
    if command == "FILTER":
        rows = filter_records(engine.registry.records(), args)
        lines = [f"OK FILTER count={len(rows)}"]
        lines.extend(record.row() for record in rows)
        return lines
    if command == "LEADERBOARD":
        metric, dept, count, ranked = leaderboard(engine.registry.records(), args)
        lines = [f"OK LEADERBOARD metric={metric} count={count}"]
        for rank, (record, value) in enumerate(ranked, start=1):
            lines.append(f"RANK rank={rank} id={record.id} value={value}")
        return lines
    if command == "REPORT":
        rows = filter_records(engine.registry.records(), args)
        return render_report(rows)
    raise InputError("SYNTAX", "unknown-command")


def run_cli(stream: TextIO, out: TextIO) -> int:
    """Consume lines until EOF or an explicit exit command."""
    engine = build_engine()
    for raw in stream:
        stripped = raw.strip()
        if not stripped:
            continue
        first = stripped.split()[0].upper()
        if first in ("EXIT", "QUIT"):
            return 0
        try:
            command, args = decode_command(raw)
            lines = dispatch(engine, command, args)
        except InputError as err:
            out.write(f"ERR {err.code}\n")
            continue
        for line in lines:
            out.write(line + "\n")
    return 0


def main() -> int:
    """Program entry point."""
    return run_cli(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
