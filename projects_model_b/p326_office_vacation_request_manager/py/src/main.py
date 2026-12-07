"""Stdin-to-stdout command router for the vacation manager."""

from __future__ import annotations

import sys

from domain import DomainError
from lexer import ProtocolError, parse_args, tokenize
from metrics import render_report
from ops import OperationEngine
from search import filter_requests


class CliApp:
    """Owns engine state and dispatches protocol commands."""

    def __init__(self) -> None:
        self.engine = OperationEngine()
        self.routes = {
            "REGISTER": self.engine.register,
            "REQUEST": self.engine.request,
            "DECIDE": self.engine.decide,
            "CANCEL": self.engine.cancel,
            "ROLLBACK": self.engine.rollback,
            "FILTER": lambda args: filter_requests(self.engine.registry, args),
            "REPORT": lambda args: render_report(self.engine.registry, args),
        }

    def handle(self, command: str, raw_args):
        """Execute one command, returning result lines and a stop flag."""
        if command not in self.routes:
            return ["ERR UNKNOWN"], False
        try:
            args = parse_args(raw_args)
            return self.routes[command](args), False
        except (ProtocolError, DomainError) as error:
            return [f"ERR {error.code}"], False


def main() -> int:
    """Consume lines until EOF or an explicit exit command."""
    app = CliApp()
    for line in sys.stdin:
        parsed = tokenize(line)
        if parsed is None:
            continue
        command, raw_args = parsed
        if command in ("EXIT", "QUIT"):
            if raw_args:
                print("ERR ARG")
                continue
            break
        lines, stop = app.handle(command, raw_args)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
