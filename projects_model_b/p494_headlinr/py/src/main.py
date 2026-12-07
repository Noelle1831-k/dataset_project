"""Headlinr command router and stdin-to-stdout protocol loop."""
import sys

from journal import Journal
from lexer import is_slug, parse_int, parse_line
from metrics import render_report
from ops import OperationEngine
from registry import Registry
from search import render_feed

HELPERS = {"topic", "source", "limit"}


def handle(command, fields, engine):
    """Dispatch one parsed command and return (output lines, stop flag)."""
    if command in ("EXIT", "QUIT"):
        return ([] if not fields else ["ERR ARGS"]), not fields
    if command == "PUBLISH":
        return engine.publish(fields), False
    if command == "REVISE":
        return engine.revise(fields), False
    if command == "RETRACT":
        return engine.retract(fields), False
    if command == "PREF":
        return engine.set_preference(fields), False
    if command == "HEADLINES":
        if not set(fields) <= HELPERS:
            return ["ERR ARGS"], False
        topic = fields.get("topic", "*")
        source = fields.get("source", "*")
        if topic != "*" and not is_slug(topic):
            return ["ERR VALUE"], False
        if source != "*" and not is_slug(source):
            return ["ERR VALUE"], False
        limit = parse_int(fields.get("limit", "10"), 1, 100)
        if limit is None:
            return ["ERR VALUE"], False
        return render_feed(engine.registry, engine.preferences, topic, source, limit), False
    if command == "ROLLBACK":
        if not set(fields) <= {"steps"}:
            return ["ERR ARGS"], False
        steps = parse_int(fields.get("steps", "1"), 1, 1000)
        if steps is None:
            return ["ERR VALUE"], False
        applied = engine.journal.rollback(steps, engine.registry, engine.preferences)
        return [f"OK ROLLBACK applied={applied}"], False
    if command == "REPORT":
        if fields:
            return ["ERR ARGS"], False
        return render_report(engine.registry, engine.preferences), False
    return ["ERR UNKNOWN"], False


def run(stream):
    """Process protocol lines until EOF or a valid early-exit command."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        command, fields, error = parse_line(raw.strip())
        if command is None:
            continue
        if error:
            lines, stop = [f"ERR {error}"], False
        else:
            lines, stop = handle(command, fields, engine)
        for line in lines:
            print(line)
        if stop:
            break


def main():
    """CLI entry point."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
