"""SecurityWatcher stdin-to-stdout command loop and table router."""

import sys

from journal import JournalLog
from lexer import parse_fields, split_line
from metrics import collect_metrics, format_report
from ops import OperationEngine
from registry import Registry
from search import parse_filters, render_rows, select_entities

SCHEMAS = {
    "REGISTER": {"id", "name", "kind", "risk"},
    "UPDATE": {"id", "risk", "status", "name"},
    "QUARANTINE": {"id"},
    "ROLLBACK": {"count"},
    "FILTER": {"status", "kind", "min_risk", "max_risk",
               "sort", "order", "limit"},
    "REPORT": set(),
    "EXIT": set(),
    "QUIT": set(),
}


def execute(engine, registry, command, fields):
    """Dispatch one decoded command and return emitted lines."""
    if command in ("EXIT", "QUIT"):
        return ["__STOP__"]
    if command == "REGISTER":
        ok, text = engine.register(fields)
        return [text]
    if command == "UPDATE":
        ok, text = engine.update(fields)
        return [text]
    if command == "QUARANTINE":
        ok, text = engine.quarantine(fields)
        return [text]
    if command == "ROLLBACK":
        ok, text = engine.rollback(fields)
        return [text]
    if command == "FILTER":
        spec, code = parse_filters(fields)
        if code is not None:
            return ["ERR " + code]
        rows = select_entities(registry.all_entities(), spec)
        return render_rows(rows)
    if command == "REPORT":
        return [format_report(collect_metrics(registry.all_entities()))]
    return ["ERR UNKNOWN_COMMAND"]


def run(lines):
    """Process protocol lines while preserving a zero exit status."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    outputs = []
    for raw in lines:
        if not raw.strip():
            continue
        tokens, code = split_line(raw)
        if code is not None:
            outputs.append("ERR " + code)
            continue
        command = tokens[0]
        if command not in SCHEMAS:
            outputs.append("ERR UNKNOWN_COMMAND")
            continue
        fields, code = parse_fields(tokens[1:], SCHEMAS[command])
        if code is not None:
            outputs.append("ERR " + code)
            continue
        result = execute(engine, registry, command, fields)
        if result and result[0] == "__STOP__":
            break
        outputs.extend(result)
    return outputs


def main():
    """Read all standard input, emit deterministic replies, exit zero."""
    data = sys.stdin.read()
    for line in run(data.splitlines()):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
