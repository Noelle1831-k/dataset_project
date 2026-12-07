"""NoteHub stdin/stdout command router."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
            "LEADERBOARD", "REPORT"}


def execute(command, fields, engine, store):
    """Dispatch one already-tokenized command to its domain service."""
    if command == "REGISTER":
        return engine.register(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "FILTER":
        return search.apply_filter(store, fields)
    if command == "LEADERBOARD":
        return search.leaderboard(store, fields)
    if command == "REPORT":
        return metrics.report(store, fields)
    return {"ok": False, "code": "UNKNOWN"}


def main():
    """Consume stdin until EOF or an explicit exit verb."""
    store = registry.Registry()
    history = journal.Journal(64)
    engine = ops.OperationEngine(store, history)
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        parsed = lexer.parse_line(raw_line)
        if not parsed["ok"]:
            print(f"ERR {parsed['code']}")
            continue
        command = parsed["command"]
        fields = parsed["fields"]
        if command in ("EXIT", "QUIT"):
            break
        if command not in COMMANDS:
            print("ERR UNKNOWN")
            continue
        result = execute(command, fields, engine, store)
        if result["ok"]:
            for line in result["lines"]:
                print(line)
        else:
            print(f"ERR {result['code']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
