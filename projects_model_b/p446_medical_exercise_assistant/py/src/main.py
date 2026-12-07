"""Table-driven stdin/stdout router for the rehabilitation assistant."""

import sys

from journal import JournalLog
from lexer import read_id, require_keys, tokenize
import metrics
import search
from ops import OperationEngine
from registry import Registry


def handle_report(engine, args):
    """Route patient reports and leaderboard reports by scope."""
    bad = require_keys(args, ("scope", "patient", "k", "condition"), ("scope",))
    if bad:
        return [bad]
    scope, err = read_id(args, "scope")
    if err:
        return [err]
    if scope == "patient":
        bad = require_keys(args, ("scope", "patient"), ("scope", "patient"))
        if bad:
            return [bad]
        patient, err = read_id(args, "patient")
        if err:
            return [err]
        stats = metrics.summarize(engine.registry, patient)
        if stats is None:
            return ["ERR NOT_FOUND"]
        if not stats:
            return ["ERR EMPTY"]
        alerts = engine.alerts_for(patient)
        return [metrics.format_patient_report(patient, stats, len(alerts))]
    if scope == "leaderboard":
        subset = {key: args[key] for key in args if key != "scope"}
        return search.handle_leaderboard(engine.registry, subset)
    return ["ERR ARG"]


def dispatch(engine, args, command):
    """Map one parsed command to output lines and a stop flag."""
    if command == "DEFINE":
        return [engine.define(args)], False
    if command == "ENROLL":
        return [engine.enroll(args)], False
    if command == "LOG":
        return [engine.log(args)], False
    if command == "FILTER":
        return search.handle_filter(engine.registry, args), False
    if command == "REPORT":
        return handle_report(engine, args), False
    if command == "ROLLBACK":
        bad = require_keys(args, ("steps",), ("steps",))
        if bad:
            return [bad], False
        from lexer import parse_int
        steps, err = parse_int(args, "steps", True, 0, 1, 50)
        if err:
            return [err], False
        return [engine.journal.rollback(engine.registry, steps)], False
    if command in ("EXIT", "QUIT"):
        return [], True
    return ["ERR UNKNOWN"], False


def main():
    """Run the deterministic protocol until EOF or an exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        command, args, error = tokenize(raw)
        if command is None:
            if error:
                print(error)
            continue
        try:
            lines, stop = dispatch(engine, args, command)
        except Exception:
            lines, stop = ["ERR STATE"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
