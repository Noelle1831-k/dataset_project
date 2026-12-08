"""ScheduleTracker table router and stdin-to-stdout command loop."""

import sys

from lexer import split_line, parse_int, valid_window, valid_limit
from registry import Registry
from journal import JournalLog
from ops import register, update, remove, rollback
from search import filter_tasks, leaderboard, render_filter, render_leaderboard
from metrics import render_report


def handle_filter(context, args):
    """Parse and execute an overlap window query."""
    if len(args) != 3:
        return ["ERR SYNTAX"]
    start = parse_int(args[0])
    end = parse_int(args[1])
    priority = parse_int(args[2])
    if start is None or end is None or priority is None:
        return ["ERR ARG"]
    if not valid_window(start, end) or not (1 <= priority <= 5):
        return ["ERR RANGE"]
    tasks = filter_tasks(context["registry"].all_tasks(), start, end, priority)
    return render_filter(tasks)


def handle_leaderboard(context, args):
    """Parse and execute a bounded top-K ranking."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_int(args[0])
    if limit is None:
        return ["ERR ARG"]
    if not valid_limit(limit):
        return ["ERR RANGE"]
    tasks = leaderboard(context["registry"].all_tasks(), limit)
    return render_leaderboard(tasks)


def dispatch(tokens, context):
    """Route one tokenized command and return output plus stop flag."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return register(context["registry"], context["journal"], args), False
    if command == "UPDATE":
        return update(context["registry"], context["journal"], args), False
    if command == "REMOVE":
        return remove(context["registry"], context["journal"], args), False
    if command == "ROLLBACK":
        return rollback(context["registry"], context["journal"], args), False
    if command == "FILTER":
        return handle_filter(context, args), False
    if command == "REPORT" and not args:
        return [render_report(context["registry"])], False
    if command == "LEADERBOARD":
        return handle_leaderboard(context, args), False
    return ["ERR SYNTAX"], False


def run(stream):
    """Consume protocol lines until EOF or an explicit exit command."""
    context = {"registry": Registry(), "journal": JournalLog()}
    for raw_line in stream:
        tokens = split_line(raw_line)
        if not tokens:
            continue
        lines, stop = dispatch(tokens, context)
        for line in lines:
            print(line)
        if stop:
            break


def main():
    """Start the CLI engine on standard input."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
