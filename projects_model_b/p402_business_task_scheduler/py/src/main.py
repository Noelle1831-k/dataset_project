"""Line-oriented scheduler CLI: decode, dispatch, and keep errors recoverable."""

import sys

from domain import Task
from journal import JournalLog
from lexer import decode_line, parse_int, require_keys, token_map
from metrics import leaderboard
from ops import OperationEngine
from registry import Registry
from search import filter_tasks


class SchedulerApp:
    """Compose repository, journal, and operation services."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, line):
        """Return (output_lines, should_stop) for one input line."""
        lexed = decode_line(line)
        if lexed.error == "EMPTY_LINE":
            return [], False
        if lexed.error:
            return [f"ERR {lexed.error}"], False
        command = lexed.command
        if command in ("EXIT", "QUIT"):
            return [], True
        values = token_map(lexed.tokens)
        if command == "REGISTER":
            err, message = self.engine.register(values)
            return ([f"ERR {err}"] if err else [message]), False
        if command == "UPDATE":
            err, message = self.engine.update(values)
            return ([f"ERR {err}"] if err else [message]), False
        if command == "ASSIGN":
            err, message = self.engine.assign(values)
            return ([f"ERR {err}"] if err else [message]), False
        if command == "PROGRESS":
            err, message = self.engine.progress(values)
            return ([f"ERR {err}"] if err else [message]), False
        if command == "FILTER":
            err, lines = filter_tasks(self.registry, values)
            return ([f"ERR {err}"] if err else lines), False
        if command == "LEADERBOARD":
            err = require_keys(values, ("top",), ("top",))
            if err:
                return [f"ERR {err}"], False
            top = parse_int(values["top"], 1, 20)
            if top is None:
                return ["ERR RANGE"], False
            return leaderboard(self.registry, top), False
        if command == "ROLLBACK":
            err = require_keys(values, ("steps",), ("steps",))
            if err:
                return [f"ERR {err}"], False
            steps = parse_int(values["steps"], 1, 1000)
            if steps is None:
                return ["ERR RANGE"], False
            ok, undone, revision = self.journal.undo(steps, self.registry)
            if not ok:
                return ["ERR EMPTY"], False
            return [f"ROLLBACK undone={undone} revision={revision}"], False
        return ["ERR SYNTAX"], False


def main():
    """Read canonical commands until EOF or an explicit exit."""
    app = SchedulerApp()
    for raw in sys.stdin:
        try:
            lines, stop = app.dispatch(raw)
        except (ValueError, KeyError, TypeError):
            lines, stop = ["ERR SYNTAX"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
