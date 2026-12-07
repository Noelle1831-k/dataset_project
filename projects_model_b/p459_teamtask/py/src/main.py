"""TeamTask command router and stdin-to-stdout loop."""
import sys

from domain import STATUSES
from journal import JournalLog
from lexer import bounded_integer, tokenize, valid_identifier
from metrics import dashboard, format_count, format_dashboard, format_rank, format_task
from ops import OperationEngine
from registry import Registry
from search import filter_tasks, leaderboard


def dispatch(tokens, engine, registry):
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARGS"], False
        return [], True
    if command == "CREATE":
        return engine.create(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        if len(args) != 2:
            return ["ERR ARGS"], False
        status = args[0].upper()
        if status != "ANY" and status not in STATUSES:
            return ["ERR STATUS"], False
        minimum, error = bounded_integer(args[1], 1, 5)
        if error:
            return ["ERR " + error], False
        rows = filter_tasks(registry.all_tasks(), status, minimum)
        return [format_task(task) for task in rows] + [format_count(len(rows))], False
    if command == "DASHBOARD":
        if len(args) != 1:
            return ["ERR ARGS"], False
        if not valid_identifier(args[0]):
            return ["ERR NAME"], False
        return [format_dashboard(dashboard(registry.all_tasks(), args[0]))], False
    if command == "LEADERBOARD":
        if len(args) != 1:
            return ["ERR ARGS"], False
        limit, error = bounded_integer(args[0], 1, 10)
        if error:
            return ["ERR " + error], False
        rows = leaderboard(registry.all_tasks(), limit)
        lines = [format_rank(index + 1, row) for index, row in enumerate(rows)]
        return lines + [format_count(len(rows))], False
    return ["ERR CMD"], False


def main():
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        lines, stop = dispatch(tokens, engine, registry)
        for output in lines:
            print(output)
        if stop:
            break


if __name__ == "__main__":
    main()
