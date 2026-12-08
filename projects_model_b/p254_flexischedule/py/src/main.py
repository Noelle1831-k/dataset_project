"""FlexiSchedule stdin/stdout router and typed command handlers."""

import sys

import domain
import journal
import metrics
import ops
import registry
import search
from lexer import ParseError, need, parse_enum, parse_int, parse_title, parse_window, tokenize


def parse_update(pairs):
    need(pairs, "id")
    changes = {}
    if "title" in pairs:
        changes["title"] = parse_title(pairs["title"])
    if "priority" in pairs:
        changes["priority"] = parse_int(pairs["priority"], 1, 5)
    if "duration" in pairs:
        changes["duration"] = parse_int(pairs["duration"], 5, 480)
        if changes["duration"] % 5:
            raise ParseError("E_VALUE")
    if "window" in pairs:
        changes["window"] = parse_window(pairs["window"])
    if "category" in pairs:
        changes["category"] = parse_enum(pairs["category"], domain.CATEGORIES)
    if "status" in pairs:
        changes["status"] = parse_enum(pairs["status"], domain.STATUSES)
    if not changes:
        raise ParseError("E_ARGS")
    return parse_int(pairs["id"], 1, 999999), changes


def parse_filter(pairs):
    spec = {}
    if "category" in pairs:
        spec["category"] = parse_enum(pairs["category"], domain.CATEGORIES)
    if "status" in pairs:
        spec["status"] = parse_enum(pairs["status"], domain.STATUSES)
    if "priority" in pairs:
        spec["priority"] = parse_int(pairs["priority"], 1, 5)
    if "priority_min" in pairs:
        spec["priority_min"] = parse_int(pairs["priority_min"], 1, 5)
    if "priority_max" in pairs:
        spec["priority_max"] = parse_int(pairs["priority_max"], 1, 5)
    if "min_slack" in pairs:
        spec["min_slack"] = parse_int(pairs["min_slack"], 0, 1440)
    if "window" in pairs:
        spec["window"] = parse_window(pairs["window"])
    return spec


def dispatch(command, pairs, store, log, engine):
    """Route one parsed command and return printable result lines."""
    if command in ("EXIT", "QUIT"):
        return ["__STOP__"]
    if command == "REGISTER":
        need(pairs, "id", "title", "priority", "duration", "window", "category")
        task = domain.make_task(
            parse_int(pairs["id"], 1, 999999), parse_title(pairs["title"]),
            parse_int(pairs["priority"], 1, 5), parse_int(pairs["duration"], 5, 480),
            parse_window(pairs["window"]), parse_enum(pairs["category"], domain.CATEGORIES),
            parse_enum(pairs["status"], domain.STATUSES) if "status" in pairs else "ACTIVE")
        if task.duration % 5:
            raise ParseError("E_VALUE")
        return engine.register(task)["lines"]
    if command == "UPDATE":
        task_id, changes = parse_update(pairs)
        return engine.update(task_id, changes)["lines"]
    if command == "REMOVE":
        need(pairs, "id")
        return engine.remove(parse_int(pairs["id"], 1, 999999))["lines"]
    if command == "ROLLBACK":
        need(pairs, "steps")
        return log.rollback(parse_int(pairs["steps"], 1, 10**9))["lines"]
    if command == "FILTER":
        spec = parse_filter(pairs)
        if "priority_min" in spec and "priority_max" in spec and spec["priority_min"] > spec["priority_max"]:
            return ["ERR E_VALUE"]
        found = search.filter_tasks(store.all_tasks(), spec)
        return [metrics.render_task(task) for task in found] + ["COUNT n=%d" % len(found)]
    if command == "LEADERBOARD":
        need(pairs, "metric")
        metric = parse_enum(pairs["metric"], {"priority", "duration", "start", "slack"})
        count = parse_int(pairs["k"], 1, 10) if "k" in pairs else 5
        category = parse_enum(pairs["category"], domain.CATEGORIES) if "category" in pairs else None
        status = parse_enum(pairs["status"], domain.STATUSES) if "status" in pairs else None
        ranked = search.leaderboard(store.all_tasks(), metric, count, category, status)
        rows = [metrics.render_rank(i + 1, task, metric, search.metric_value(task, metric))
                for i, task in enumerate(ranked)]
        return rows + ["COUNT n=%d" % len(ranked)]
    if command == "REPORT":
        return [metrics.report(store.all_tasks())]
    return ["ERR E_SYNTAX"]


def main():
    """Create the isolated session and run until EXIT, QUIT or EOF."""
    store = registry.Repository()
    log = journal.JournalLog(store)
    engine = ops.OperationEngine(store, log)
    for line in sys.stdin:
        command, pairs, error = tokenize(line)
        if command is None:
            continue
        if error:
            print("ERR " + error)
            continue
        try:
            lines = dispatch(command, pairs, store, log, engine)
        except ParseError as exc:
            lines = ["ERR " + exc.code]
        except ValueError:
            lines = ["ERR E_VALUE"]
        if lines and lines[0] == "__STOP__":
            break
        for line in lines:
            print(line)


if __name__ == "__main__":
    main()
