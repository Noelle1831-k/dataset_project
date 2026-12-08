"""ScheduleFlex stdin-to-stdout command router."""

import sys

from lexer import LexError, parse_line
from metrics import render_report, render_tasks
from ops import OperationEngine
from search import apply_filter, build_filter


class ScheduleCli:
    """Table-driven table command router with graceful protocol errors."""

    def __init__(self):
        self.engine = OperationEngine()

    def route(self, line):
        """Decode one input line and return output lines plus a stop flag."""
        try:
            parsed = parse_line(line)
        except LexError as error:
            return [f"ERR {error.code}"], False
        if parsed is None:
            return [], False
        command, args = parsed
        if command in ("EXIT", "QUIT"):
            return [], True
        try:
            if command == "FILTER":
                spec = build_filter(args)
                tasks = self.engine.repository.all_tasks()
                return render_tasks(apply_filter(tasks, spec)), False
            if command == "REPORT":
                if args:
                    raise LexError("SYNTAX")
                repo = self.engine.repository
                return render_report(
                    repo.all_tasks(), repo.window_begin, repo.window_end
                ), False
            method = {
                "REGISTER": self.engine.register,
                "UPDATE": self.engine.update,
                "REMOVE": self.engine.remove,
                "WINDOW": self.engine.window,
                "SCHEDULE": self.engine.schedule,
                "ROLLBACK": self.engine.rollback,
            }.get(command)
            if method is None:
                raise LexError("UNKNOWN")
            _, lines = method(args)
            return lines, False
        except LexError as error:
            return [f"ERR {error.code}"], False
        except (TypeError, ValueError, OverflowError):
            return ["ERR SYNTAX"], False

    def run(self):
        """Consume standard input until EXIT, QUIT, or EOF."""
        for raw in sys.stdin:
            lines, stop = self.route(raw)
            for line in lines:
                print(line)
            if stop:
                break
        return 0


def main():
    return ScheduleCli().run()


if __name__ == "__main__":
    raise SystemExit(main())
