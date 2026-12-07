"""Line-protocol router and stdin-to-stdout CLI loop."""

import sys

from domain import MAX_ID, validate_lang
from journal import Journal
from lexer import CliError, get_int, parse_line, reject_unknown, require_fields
from metrics import compute_stats, format_rank, format_snippet, report_summary
from ops import OperationEngine
from registry import Repository
import search


def dispatch(command, fields, engine, registry):
    """Route one validated command and return output lines."""
    if command == "REGISTER":
        return [engine.register(fields)]
    if command == "UPDATE":
        return [engine.update(fields)]
    if command == "REMOVE":
        return [engine.remove(fields)]
    if command == "ROLLBACK":
        return [engine.rollback(fields)]
    if command == "FILTER":
        total, rows = search.filter_items(registry.items(), fields)
        return [f"FILTER total={total} shown={len(rows)}"] + [format_snippet(row) for row in rows]
    if command == "LEADERBOARD":
        total, rows = search.leaderboard(registry.items(), fields)
        lines = [f"LEADERBOARD total={total} shown={len(rows)}"]
        for position, row in enumerate(rows, 1):
            lines.append(format_rank(position, row))
        return lines
    if command == "REPORT":
        reject_unknown(fields, ("id", "lang"))
        if "id" in fields and "lang" in fields:
            raise CliError("BAD_ARG")
        if "id" in fields:
            ident = get_int(fields, "id", 1, MAX_ID)
            snippet = registry.get(ident)
            if snippet is None:
                raise CliError("NOT_FOUND")
            return [format_snippet(snippet)]
        lang = validate_lang(fields["lang"]) if "lang" in fields else None
        pool = registry.items()
        if lang is not None:
            pool = [item for item in pool if item.lang == lang]
        return [report_summary(pool, lang)]
    raise CliError("BAD_CMD")


def main():
    """Consume stdin lines until EOF or an explicit stop command."""
    registry = Repository()
    engine = OperationEngine(registry, Journal())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            command, fields = parse_line(line)
            command = command.upper()
            if command in ("EXIT", "QUIT"):
                break
            output = dispatch(command, fields, engine, registry)
            for rendered in output:
                print(rendered)
        except CliError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
