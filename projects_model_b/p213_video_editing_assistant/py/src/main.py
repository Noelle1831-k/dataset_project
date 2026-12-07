"""Video editing protocol router and stdin/stdout loop."""

import sys

from domain import ACTIONS, SORTS, METRICS
from lexer import LexError, split_line, parse_int, parse_id, parse_enum, require_range, reject_keys
from metrics import report_lines
from ops import OperationEngine
from registry import ClipRegistry
from search import filter_lines, leaderboard, is_action


def handle(command, pairs):
    """Dispatch one parsed command against the shared engine."""
    engine = handle.engine
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        reject_keys(pairs, {"id", "dur", "quality", "motion", "tilt"})
        cid = parse_id(pairs)
        duration = require_range(parse_int(pairs, "dur"), 1000, 600000)
        quality = require_range(parse_int(pairs, "quality"), 0, 100)
        motion = require_range(parse_int(pairs, "motion"), 0, 100)
        tilt = require_range(parse_int(pairs, "tilt"), 0, 100)
        return engine.register(cid, duration, quality, motion, tilt), False
    if command == "UPDATE":
        reject_keys(pairs, {"id", "quality", "motion", "tilt"})
        cid = parse_id(pairs)
        values = []
        for key in ("quality", "motion", "tilt"):
            values.append(require_range(parse_int(pairs, key, False, None), 0, 100)
                           if key in pairs else None)
        if all(value is None for value in values):
            raise LexError("ARG")
        return engine.update(cid, *values), False
    if command == "REMOVE":
        reject_keys(pairs, {"id"})
        return engine.remove(parse_id(pairs)), False
    if command == "ROLLBACK":
        reject_keys(pairs, {"n"})
        return engine.rollback(require_range(parse_int(pairs, "n"), 1, 64)), False
    if command == "FILTER":
        reject_keys(pairs, {"qmin", "qmax", "dmax", "action", "sort", "order", "k"})
        qmin = require_range(parse_int(pairs, "qmin", False, 0), 0, 100)
        qmax = require_range(parse_int(pairs, "qmax", False, 100), 0, 100)
        dmax = require_range(parse_int(pairs, "dmax", False, 600000), 1, 600000)
        action = parse_enum(pairs, "action", {item.lower() for item in ACTIONS}, False, None)
        action = action.upper() if action else None
        sort_key = parse_enum(pairs, "sort", set(SORTS), False, "score")
        order = parse_enum(pairs, "order", {"asc", "desc"}, False, "desc")
        limit = require_range(parse_int(pairs, "k", False, 100), 0, 100)
        return filter_lines(engine.registry.all(), qmin=qmin, qmax=qmax, dmax=dmax,
                            action=action, sort_key=sort_key,
                            descending=order == "desc", limit=limit), False
    if command == "LEADERBOARD":
        reject_keys(pairs, {"k", "metric", "order"})
        limit = require_range(parse_int(pairs, "k"), 1, 50)
        metric = parse_enum(pairs, "metric", set(METRICS), False, "score")
        order = parse_enum(pairs, "order", {"asc", "desc"}, False, "desc")
        rows = leaderboard(engine.registry.all(), limit, metric, order == "desc")
        return [f"COUNT {len(rows)}"] + rows, False
    if command == "REPORT":
        if pairs:
            raise LexError("ARG")
        return report_lines(engine.registry.all()), False
    return ["ERR CMD"], False


def main():
    """Read protocol lines until EOF or an explicit exit command."""
    handle.engine = OperationEngine(ClipRegistry())
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        try:
            parsed = split_line(line)
            if parsed is None:
                continue
            lines, stop = handle(parsed[0], parsed[1])
        except LexError as exc:
            lines, stop = ["ERR " + exc.code], False
        except (ValueError, KeyError):
            lines, stop = ["ERR ARG"], False
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
