"""Warlords stdin-to-stdout command router."""
import sys

from journal import Journal
from lexer import in_range, parse_int, parse_terrain, tokenize
from metrics import render_filter, render_leaderboard
from ops import OperationEngine
from registry import Registry
import search


class WarlordsCLI:
    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.operations = OperationEngine(self.registry, self.journal)

    def dispatch(self, tokens):
        command = tokens[0]
        args = tokens[1:]
        if command == "REGISTER":
            return self._single(self.operations.register(args))
        if command == "RECRUIT":
            return self._single(self.operations.recruit(args))
        if command == "UPGRADE":
            return self._single(self.operations.upgrade(args))
        if command == "MARCH":
            return self._single(self.operations.march(args))
        if command == "ROLLBACK":
            return self._single(self.operations.rollback(args))
        if command == "FILTER":
            return self._filter(args)
        if command == "LEADERBOARD":
            return self._leaderboard(args)
        return [f"ERR UNKNOWN"], False

    def _single(self, result):
        code, line = result
        if code is not None:
            return [f"ERR {code}"], False
        return [line], False

    def _filter(self, args):
        if len(args) != 2:
            return ["ERR ARGS"], False
        terrain = parse_terrain(args[0])
        if terrain is None:
            return ["ERR TERRAIN"], False
        minimum = parse_int(args[1])
        if minimum is None:
            return ["ERR ARGS"], False
        if not in_range(minimum, 0, 100000000):
            return ["ERR RANGE"], False
        rows = search.filter_entries(self.registry, terrain, minimum)
        return render_filter(rows), False

    def _leaderboard(self, args):
        if len(args) != 1:
            return ["ERR ARGS"], False
        limit = parse_int(args[0])
        if limit is None:
            return ["ERR ARGS"], False
        if not in_range(limit, 1, 10):
            return ["ERR RANGE"], False
        rows = search.leaderboard_entries(self.registry, limit)
        return render_leaderboard(self.registry, rows), False

    def run(self):
        for raw_line in sys.stdin:
            tokens = tokenize(raw_line)
            if not tokens:
                continue
            if tokens[0] in ("EXIT", "QUIT"):
                break
            lines, stop = self.dispatch(tokens)
            for line in lines:
                print(line)
            if stop:
                break
        return 0


if __name__ == "__main__":
    raise SystemExit(WarlordsCLI().run())
