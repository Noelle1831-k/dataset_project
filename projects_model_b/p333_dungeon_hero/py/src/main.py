"""Dungeon Hero stdin/stdout command router."""

import sys

from domain import ACTIONS, CLASSES, LIMITS, SORTS, STATUSES, valid_id
from journal import JournalLog
from lexer import command_of, normalized, to_int, tokenize, unpack_pairs
from metrics import MetricsCalculator, format_hero, format_rank, format_report, format_stats
from ops import OperationEngine
from registry import Registry
import search

COMMANDS = {"REGISTER", "ACT", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"}
PAIR_LIMIT = 1000000000


class DungeonCLI:
    """Coordinates parsing, domain operations and rendered lines."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)
        self.metrics = MetricsCalculator()

    def handle(self, line):
        """Route one physical line; return (output lines, stop flag)."""
        if not line.strip():
            return ("", False)
        tokens = tokenize(line)
        if tokens is None:
            return ("ERR SYNTAX", False)
        command = command_of(tokens, COMMANDS)
        if command is None:
            return ("ERR CMD", False)
        if command in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                return ("ERR SYNTAX", False)
            return ("BYE", True)
        if command == "REGISTER":
            return (self._register(tokens[1:]), False)
        if command == "ACT":
            return (self._act(tokens[1:]), False)
        if command == "ROLLBACK":
            return (self._rollback(tokens[1:]), False)
        if command == "FILTER":
            return (self._filter(tokens[1:]), False)
        if command == "LEADERBOARD":
            return (self._leaderboard(tokens[1:]), False)
        return (self._report(tokens[1:]), False)

    def _decode(self, tokens, allowed, required):
        """Decode a token slice and classify malformed pairs as SYNTAX."""
        values = unpack_pairs(tokens, allowed, required)
        return values

    def _register(self, tokens):
        allowed = ("hero", "class", "hp", "atk", "def", "gold", "floor")
        values = self._decode(tokens, allowed, allowed)
        if values is None:
            return "ERR SYNTAX"
        if not valid_id(values["hero"]):
            return "ERR ARGS"
        return self.engine.register(values, values["hero"])

    def _act(self, tokens):
        values = self._decode(tokens, ("hero", "action", "power"),
                             ("hero", "action", "power"))
        if values is None:
            return "ERR SYNTAX"
        if not valid_id(values["hero"]):
            return "ERR ARGS"
        return self.engine.act(values, values["hero"])

    def _rollback(self, tokens):
        values = self._decode(tokens, ("hero", "steps"), ("hero", "steps"))
        if values is None:
            return "ERR SYNTAX"
        if not valid_id(values["hero"]):
            return "ERR ARGS"
        steps = to_int(values["steps"], 1, 64)
        return self.engine.rollback(values, values["hero"], steps)

    def _filter(self, tokens):
        values = self._decode(tokens, ("class", "status", "min_score", "max_hp"), ())
        if values is None:
            return "ERR SYNTAX"
        if not values:
            return "ERR ARGS"
        class_name = None
        status = None
        min_score = None
        max_hp = None
        if "class" in values:
            class_name = normalized(values["class"])
            if class_name not in CLASSES:
                return "ERR CLASS"
        if "status" in values:
            status = normalized(values["status"])
            if status not in STATUSES:
                return "ERR STATUS"
        if "min_score" in values:
            min_score = to_int(values["min_score"], 0, PAIR_LIMIT)
            if min_score is None:
                return "ERR ARGS"
        if "max_hp" in values:
            max_hp = to_int(values["max_hp"], 0, 9999)
            if max_hp is None:
                return "ERR ARGS"
        selected = search.matching(self.registry.ordered(), class_name,
                                   status, min_score, max_hp)
        lines = ["FILTER count=%d" % len(selected)]
        if not selected:
            lines.append("EMPTY")
        else:
            for hero in selected:
                lines.append(format_hero(hero))
        return "\n".join(lines)

    def _leaderboard(self, tokens):
        values = self._decode(tokens, ("top", "sort"), ("top",))
        if values is None:
            return "ERR SYNTAX"
        top = to_int(values["top"], 1, 100)
        if top is None:
            return "ERR ARGS"
        sort_field = normalized(values.get("sort", "score"))
        if sort_field not in SORTS:
            return "ERR ARGS"
        ranked = search.leaderboard(self.registry.ordered(), top, sort_field)
        lines = ["LEADERBOARD n=%d sort=%s" % (len(ranked), sort_field)]
        if not ranked:
            lines.append("EMPTY")
        else:
            for index, hero in enumerate(ranked, 1):
                lines.append(format_rank(index, hero))
        return "\n".join(lines)

    def _report(self, tokens):
        values = self._decode(tokens, ("hero",), ("hero",))
        if values is None:
            return "ERR SYNTAX"
        hero = self.registry.get(values["hero"])
        if hero is None:
            return "ERR NOTFOUND"
        stats = self.metrics.calculate(self.registry.ordered())
        return "\n".join([format_report(hero), format_stats(stats)])


def main():
    """Stream commands until EOF, EXIT, or QUIT."""
    cli = DungeonCLI()
    for raw_line in sys.stdin:
        lines, stop = cli.handle(raw_line)
        if lines:
            print(lines)
        if stop:
            break


if __name__ == "__main__":
    main()
