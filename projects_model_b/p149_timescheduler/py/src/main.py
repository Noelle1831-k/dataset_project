"""Command router and deterministic stdin-to-stdout loop."""

import sys

from domain import make_task, status_name, task_line
from journal import JournalLog
from lexer import CommandError, parse_filter_args, parse_id, parse_int, parse_title, tokenize
from metrics import build_report
from ops import OperationEngine
from registry import Registry
from search import filter_lines, leaderboard_lines


def dispatch(tokens, repository, engine):
    """Execute one tokenized command and return output lines."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "REGISTER":
        if len(args) != 4:
            raise CommandError("SYNTAX")
        task = make_task(parse_id(args[0]), parse_title(args[1]), parse_int(args[2], 0, 100), parse_int(args[3], 1, 1440))
        engine.register(task)
        return ["OK REGISTERED %s" % task.task_id]
    if command == "UPDATE":
        if len(args) != 3:
            raise CommandError("SYNTAX")
        task_id = parse_id(args[0])
        field = args[1].lower()
        if field == "title":
            value = parse_title(args[2])
        elif field == "priority":
            value = parse_int(args[2], 0, 100)
        elif field == "duration":
            value = parse_int(args[2], 1, 1440)
        elif field == "status":
            value = status_name(args[2])
        else:
            raise CommandError("FIELD")
        engine.update(task_id, field, value)
        return ["OK UPDATED %s %s" % (task_id, field)]
    if command == "SCHEDULE":
        if len(args) != 2:
            raise CommandError("SYNTAX")
        engine.schedule(parse_id(args[0]), parse_int(args[1], 0, 1439))
        task = repository.get(args[0])
        return ["OK SCHEDULED %s %d %d" % (task.task_id, task.start, task.end())]
    if command == "REMOVE":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        task_id = parse_id(args[0])
        engine.remove(task_id)
        return ["OK REMOVED %s" % task_id]
    if command == "ROLLBACK":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        count = parse_int(args[0], 1, 100)
        engine.rollback(count)
        return ["OK ROLLED_BACK %d" % count]
    if command == "INSPECT":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        task = repository.get(parse_id(args[0]))
        if task is None:
            raise CommandError("NOT_FOUND")
        return [task_line(task)]
    if command == "FILTER":
        return filter_lines(repository.all_tasks(), parse_filter_args(args))
    if command == "LEADERBOARD":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        count = parse_int(args[0], 1, 50)
        return leaderboard_lines(repository.all_tasks(), count)
    if command == "REPORT":
        if args:
            raise CommandError("SYNTAX")
        return [build_report(repository.all_tasks())]
    raise CommandError("UNKNOWN_CMD")


def main():
    """Run the line engine until EOF or an explicit exit command."""
    repository = Registry()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        try:
            for output in dispatch(tokens, repository, engine):
                print(output)
        except CommandError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
