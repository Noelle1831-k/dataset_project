"""Command router and stdin-to-stdout loop for Breakneck Racer."""

import sys
from lexer import Fault, parse_line, int_in, require_keys
from registry import CarRepository
from journal import JournalLog
from ops import OperationEngine
from search import filter_cars, leaderboard
from metrics import format_summary, format_error

MAX_ROLLBACK = 32


class CommandRouter:
    """Dispatch one parsed line to the owning domain service."""

    def __init__(self):
        self.repo = CarRepository()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.repo, self.journal)

    def route(self, command, args):
        if command == "REGISTER":
            return self.engine.register(args), False
        if command == "TUNE":
            return self.engine.tune(args), False
        if command == "RACE":
            return self.engine.race(args), False
        if command == "ROLLBACK":
            require_keys(args, ("n",))
            steps = int_in(args["n"], 1, MAX_ROLLBACK)
            return self.journal.rollback(steps, self.repo), False
        if command == "FILTER":
            return filter_cars(self.repo, args), False
        if command == "LEADERBOARD":
            require_keys(args, ("k",), ("sort",))
            count = int_in(args["k"], 1, 10)
            sort_key = args.get("sort", "points")
            if sort_key not in ("points", "best", "races"):
                raise Fault("ARG")
            lines = leaderboard(self.repo, count, sort_key)
            lines.append(format_summary(self.repo))
            return lines, False
        if command == "EXIT":
            require_keys(args, (), ())
            return ["BYE"], True
        raise Fault("SYNTAX")


def run():
    """Process stdin until EOF or an explicit EXIT command."""
    router = CommandRouter()
    for raw in sys.stdin:
        try:
            command, args = parse_line(raw)
            if command is None:
                continue
            lines, stop = router.route(command, args)
            for line in lines:
                print(line)
            if stop:
                break
        except Fault as fault:
            print(format_error(fault.code))
        except Exception:
            print(format_error("INTERNAL"))


if __name__ == "__main__":
    run()
