"""stdin-to-stdout command router for the ScheduleSmart engine."""

import sys

from domain import render_task
from lexer import decode_int, only_keys, tokenize
from metrics import render_report, summarize
from ops import OperationEngine
from registry import TaskRegistry
from search import SORT_MODES, filter_tasks, schedule_tasks


def _emit(engine, command, args):
    """Dispatch one decoded command and return output lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            return ["ERR BAD_ARG"], False
        return [], True
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "INSPECT":
        if not only_keys(args, {"id"}) or set(args) != {"id"}:
            return ["ERR BAD_ARG"], False
        task = engine.registry.get(args["id"])
        if task is None:
            return ["ERR NOT_FOUND"], False
        return ["TASK " + render_task(task)], False
    if command == "REPORT":
        if args:
            return ["ERR BAD_ARG"], False
        return [render_report(summarize(engine.registry.all()))], False
    if command == "FILTER":
        allowed = {"min_priority", "max_deadline", "sort", "limit"}
        if not only_keys(args, allowed):
            return ["ERR BAD_ARG"], False
        min_priority = decode_int(args, "min_priority", False, 0, 0, 100)
        max_deadline = decode_int(args, "max_deadline", False, 1000000, 0, 1000000)
        limit = decode_int(args, "limit", False, 1000000, 0, 1000000)
        mode = args.get("sort", "priority")
        if min_priority is None or max_deadline is None or limit is None:
            return ["ERR BAD_ARG"], False
        if mode not in SORT_MODES:
            return ["ERR BAD_ARG"], False
        rows = filter_tasks(engine.registry.all(), min_priority, max_deadline, mode, limit)
        lines = ["ROW " + render_task(task) for task in rows]
        lines.append("COUNT n=%d" % len(rows))
        return lines, False
    if command == "SCHEDULE":
        if not only_keys(args, {"start", "days", "capacity"}) or set(args) != {
                "start", "days", "capacity"}:
            return ["ERR BAD_ARG"], False
        start = decode_int(args, "start", True, 0, 0, 1000000)
        days = decode_int(args, "days", True, 0, 1, 3650)
        capacity = decode_int(args, "capacity", True, 0, 1, 100000)
        if start is None or days is None or capacity is None:
            return ["ERR BAD_ARG"], False
        return schedule_tasks(engine.registry.all(), start, days, capacity), False
    return ["ERR BAD_CMD"], False


def run(stream):
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine(TaskRegistry())
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        command, args, error = tokenize(line)
        if error is not None:
            print("ERR " + error)
            continue
        lines, stop = _emit(engine, command, args)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
