"""SafeScan CLI router: stdin -> stdout line protocol."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from journal import JournalLog  # noqa: E402
from lexer import parse_id, parse_uint, split_line  # noqa: E402
from metrics import compute_stats, format_record, format_report  # noqa: E402
from ops import OperationEngine  # noqa: E402
from registry import Registry  # noqa: E402
from search import FILTER_MODES, decode_filter, filter_records, leaderboard_lines  # noqa: E402

NUMERIC_MODES = ("minrisk", "maxrisk", "minsize")


class Shell:
    """Holds the engine state and routes one command per call."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, verb, args):
        """Return (lines, stop_flag)."""
        if verb is None:
            return ["ERR SYNTAX"], False
        if verb in ("EXIT", "QUIT"):
            if args:
                return ["ERR SYNTAX"], False
            return [], True
        if verb == "REPORT":
            if args:
                return ["ERR SYNTAX"], False
            return format_report(compute_stats(self.registry.records())), False
        if verb == "INSPECT":
            return self._inspect(args), False
        if verb == "FILTER":
            return self._filter(args), False
        if verb == "LEADERBOARD":
            return self._leaderboard(args), False
        if verb in ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK"):
            return self.engine.execute(verb, args), False
        return ["ERR UNKNOWN"], False

    def _inspect(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        rid = parse_id(args[0])
        if rid is None:
            return ["ERR ARG"]
        record = self.registry.get(rid)
        if record is None:
            return ["ERR NOTFOUND"]
        return [format_record(record)]

    def _filter(self, args):
        if len(args) != 2:
            return ["ERR SYNTAX"]
        mode = args[0].lower()
        if mode not in FILTER_MODES:
            return ["ERR ARG"]
        needle = decode_filter(mode, args[1])
        if needle is None:
            return ["ERR BOUNDS" if mode in NUMERIC_MODES else "ERR ARG"]
        rows = filter_records(self.registry.records(), mode, needle)
        return rows if rows else ["EMPTY"]

    def _leaderboard(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        k = parse_uint(args[0], 1, 64)
        if k is None:
            return ["ERR BOUNDS"]
        if self.registry.size() == 0:
            return ["EMPTY"]
        return leaderboard_lines(self.registry.records(), k)


def run():
    """Consume stdin until EOF or an exit verb."""
    shell = Shell()
    for raw in sys.stdin:
        if raw.strip() == "":
            continue
        verb, args = split_line(raw)
        lines, stop = shell.dispatch(verb, args)
        for line in lines:
            print(line)
        if stop:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(run())
