"""SchedulePlanner stdin-to-stdout command router."""

import sys

from lexer import ParseIssue, decode_int, parse_args, require_keys, tokenize
from metrics import rank_line, report_line, task_line
from ops import OperationEngine
from registry import Registry
from journal import JournalLog
from search import filter_tasks, leaderboard


def dispatch(command, args, engine):
    """Execute one parsed command; return (lines, stop)."""
    if command == "REGISTER":
        return [engine.register(args)], False
    if command == "UPDATE":
        return [engine.update(args)], False
    if command == "REMOVE":
        return [engine.remove(args)], False
    if command == "ROLLBACK":
        return [engine.rollback(args)], False
    if command == "FILTER":
        selected = filter_tasks(engine.registry.all_tasks(), args)
        return [task_line(task) for task in selected] + [
            "FILTER count={}".format(len(selected))
        ], False
    if command == "LEADERBOARD":
        require_keys(args, {"k"}, set())
        k = decode_int(args, "k") if "k" in args else 5
        if k < 1 or k > 20:
            raise ParseIssue("DOMAIN")
        ranked = leaderboard(engine.registry.all_tasks(), k)
        return [rank_line(index + 1, task) for index, task in enumerate(ranked)] + [
            "LEADERBOARD count={}".format(len(ranked))
        ], False
    if command == "REPORT":
        require_keys(args, set(), set())
        return [report_line(engine.registry.all_tasks())], False
    if command in ("EXIT", "QUIT"):
        if args:
            raise ParseIssue("ARG")
        return [], True
    raise ParseIssue("UNKNOWN_CMD")


def run_stream(stream):
    """Process all non-blank lines until EOF or an exit command."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        if not raw.strip():
            continue
        tokens = tokenize(raw)
        command = tokens[0]
        try:
            args = parse_args(tokens[1:])
            lines, stop = dispatch(command, args, engine)
            for line in lines:
                print(line)
            if stop:
                break
        except ParseIssue as issue:
            print("ERR {}".format(issue.code))
    return 0


def main():
    """CLI entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
