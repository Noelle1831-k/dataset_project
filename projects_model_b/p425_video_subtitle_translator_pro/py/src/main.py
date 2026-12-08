import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from journal import JournalLog
from lexer import parse_line
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import SearchEngine


class Application:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.registry, self.journal)
        self.search = SearchEngine(self.registry)
        self.metrics = MetricsCalculator(self.registry)
        self.routes = {
            "REGISTER": self.ops.register,
            "UPDATE": self.ops.update,
            "FINALIZE": self.ops.finalize,
            "REMOVE": self.ops.remove,
            "ROLLBACK": self.ops.rollback,
            "FILTER": self.search.filter_jobs,
        }

    def handle(self, parsed):
        command = parsed.command
        if command in ("EXIT", "QUIT"):
            if parsed.args:
                return [f"ERR ARG"], True
            return [], True
        if command == "REPORT":
            if parsed.args:
                return ["ERR ARG"], False
            return self.metrics.summarize(), False
        route = self.routes.get(command)
        if route is None:
            return ["ERR COMMAND"], False
        _, lines = route(parsed.args)
        return lines, False


def run_stream(source):
    app = Application()
    for raw in source:
        parsed = parse_line(raw)
        if not parsed.command:
            continue
        if parsed.error:
            print(f"ERR {parsed.error}")
            continue
        lines, stop = app.handle(parsed)
        for line in lines:
            print(line)
        if stop:
            break


def main():
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
