"""Command router and stdin-to-stdout loop for the match simulation."""

import sys

from lexer import (
    parse_tokens, parse_int, parse_id, is_name, require, exclusive,
    MAX_SEED, MAX_UNDO, MAX_LIMIT,
)
from domain import TYPE_ORD, valid_venue, valid_weather
from registry import MatchRegistry, build_match
from journal import make_journal
from ops import OperationEngine
from search import leaderboard_lines, SORT_KEYS
from metrics import format_state, format_score


class CommandLine:
    """Composition root wiring registry, journal, engine and renderers."""

    __slots__ = ("registry", "journal", "engine")

    def __init__(self):
        self.registry = MatchRegistry()
        self.journal = make_journal()
        self.engine = OperationEngine(self.journal)

    def handle_init(self, params):
        allowed = ("id", "home", "away", "venue", "weather", "seed")
        if not exclusive(params, allowed):
            return ["ERR SYNTAX"]
        if not require(params, *allowed):
            return ["ERR ARG"]
        mid = parse_id(params["id"])
        if mid is None or not is_name(params["home"]) or not is_name(params["away"]):
            return ["ERR ARG"]
        if not valid_venue(params["venue"]) or not valid_weather(params["weather"]):
            return ["ERR ARG"]
        seed = parse_int(params["seed"], -MAX_SEED, MAX_SEED)
        if seed is None:
            return ["ERR ARG"]
        if self.registry.contains(mid):
            return ["ERR DUP"]
        match = build_match({
            "id": mid, "home": params["home"], "away": params["away"],
            "venue": params["venue"], "weather": params["weather"], "seed": seed,
        })
        self.registry.add(match)
        self.journal.push(mid, match.snapshot())
        return ["OK INIT %s home=%s away=%s venue=%s weather=%s seed=%d" % (
            mid, match.home, match.away, match.venue, match.weather, match.seed,
        )]

    def handle_act(self, params):
        allowed = ("id", "side", "type")
        if not exclusive(params, allowed):
            return ["ERR SYNTAX"]
        if not require(params, *allowed):
            return ["ERR ARG"]
        mid = parse_id(params["id"])
        if mid is None:
            return ["ERR ARG"]
        match = self.registry.get(mid)
        if match is None:
            return ["ERR NOTFOUND"]
        side = params["side"]
        kind = params["type"]
        if side not in ("home", "away") or kind not in TYPE_ORD:
            return ["ERR ARG"]
        result = self.engine.resolve(match, side, kind)
        return ["OK ACT %s t=%d side=%s type=%s result=%s score=%d-%d" % (
            mid, match.tick, side, kind, result,
            match.score["home"], match.score["away"],
        )]

    def handle_undo(self, params):
        if not exclusive(params, ("id", "count")):
            return ["ERR SYNTAX"]
        if not require(params, "id"):
            return ["ERR ARG"]
        mid = parse_id(params["id"])
        if mid is None:
            return ["ERR ARG"]
        match = self.registry.get(mid)
        if match is None:
            return ["ERR NOTFOUND"]
        count = 1
        if "count" in params:
            count = parse_int(params["count"], 1, MAX_UNDO)
            if count is None:
                return ["ERR ARG"]
        applied = self.engine.undo(match, count)
        if applied == 0:
            return ["ERR EMPTY"]
        return ["OK UNDO %s t=%d undone=%d score=%d-%d" % (
            mid, match.tick, applied,
            match.score["home"], match.score["away"],
        )]

    def handle_lookup(self, params, renderer):
        if not exclusive(params, ("id",)):
            return ["ERR SYNTAX"]
        if not require(params, "id"):
            return ["ERR ARG"]
        mid = parse_id(params["id"])
        if mid is None:
            return ["ERR ARG"]
        match = self.registry.get(mid)
        if match is None:
            return ["ERR NOTFOUND"]
        return [renderer(match)]

    def handle_board(self, params):
        if not exclusive(params, ("sort", "limit")):
            return ["ERR SYNTAX"]
        sort_key = params.get("sort", "pts")
        if sort_key not in SORT_KEYS:
            return ["ERR ARG"]
        limit = 3
        if "limit" in params:
            limit = parse_int(params["limit"], 1, MAX_LIMIT)
            if limit is None:
                return ["ERR ARG"]
        return leaderboard_lines(self.registry.ordered(), sort_key, limit)

    def dispatch(self, line):
        command, params = parse_tokens(line)
        if command is None:
            return ["ERR SYNTAX"], False
        if command in ("EXIT", "QUIT"):
            return [], True
        if command == "INIT":
            return self.handle_init(params), False
        if command == "ACT":
            return self.handle_act(params), False
        if command == "UNDO":
            return self.handle_undo(params), False
        if command == "STATE":
            return self.handle_lookup(params, format_state), False
        if command == "SCORE":
            return self.handle_lookup(params, format_score), False
        if command == "LEADERBOARD":
            return self.handle_board(params), False
        return ["ERR SYNTAX"], False

    def run(self):
        """Read protocol lines until EXIT, QUIT or end of input."""
        for raw in sys.stdin:
            line = raw.strip()
            if not line:
                continue
            try:
                lines, stop = self.dispatch(line)
            except Exception:
                lines, stop = ["ERR ARG"], False
            for output in lines:
                print(output)
            if stop:
                break
        return 0


def main():
    return CommandLine().run()


if __name__ == "__main__":
    raise SystemExit(main())
