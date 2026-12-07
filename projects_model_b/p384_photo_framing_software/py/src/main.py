"""Command router and stdin-to-stdout framing CLI loop."""

import sys

from domain import build_frame, DomainError, EFFECT_BONUS, STYLE_BONUS
from journal import Journal
from lexer import (LexError, decode_choice, decode_filter_clauses, decode_id,
                   decode_int, split_pairs)
from metrics import detail, summarize
from ops import OperationEngine
from registry import Registry
from search import filter_frames, leaderboard


def decode_updates(tokens):
    """Convert raw update clauses into typed field replacements."""
    changes = []
    for key, raw in split_pairs(tokens):
        if key == "style":
            changes.append((key, decode_choice(raw, STYLE_BONUS)))
        elif key == "effect":
            changes.append((key, decode_choice(raw, EFFECT_BONUS)))
        elif key == "width":
            changes.append((key, decode_int(raw, 1, 2000)))
        else:
            changes.append((key, decode_int(raw, 0, 500)))
    return changes


class Application:
    """Owns the registry, journal, and operation facade."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, tokens):
        """Handle one tokenized line and return protocol text or None."""
        command = tokens[0]
        if command in ("EXIT", "QUIT"):
            return None
        if command == "REGISTER":
            if len(tokens) != 6:
                raise LexError("SYNTAX")
            frame = build_frame(decode_id(tokens[1]),
                                decode_choice(tokens[2], STYLE_BONUS),
                                decode_int(tokens[3], 1, 2000),
                                decode_int(tokens[4], 0, 500),
                                decode_choice(tokens[5], EFFECT_BONUS))
            return self.engine.register(frame)
        if command == "UPDATE":
            if len(tokens) < 3:
                raise LexError("SYNTAX")
            return self.engine.update(decode_id(tokens[1]),
                                      decode_updates(tokens[2:]))
        if command == "REMOVE":
            if len(tokens) != 2:
                raise LexError("SYNTAX")
            return self.engine.remove(decode_id(tokens[1]))
        if command == "ROLLBACK":
            if len(tokens) != 2:
                raise LexError("SYNTAX")
            return self.engine.rollback(decode_int(tokens[1], 1, 1000000))
        if command == "FILTER":
            return filter_frames(self.registry.all_frames(),
                                 decode_filter_clauses(tokens[1:]))
        if command == "LEADERBOARD":
            if len(tokens) != 2:
                raise LexError("SYNTAX")
            return leaderboard(self.registry.all_frames(),
                               decode_int(tokens[1], 1, 100))
        if command == "REPORT":
            if len(tokens) == 1 or (len(tokens) == 2 and tokens[1] == "ALL"):
                return summarize(self.registry.all_frames())
            if len(tokens) == 2:
                frame = self.registry.get(decode_id(tokens[1]))
                return detail(frame, self.journal.revision())
            raise LexError("SYNTAX")
        raise LexError("UNKNOWN_COMMAND")


def run():
    """Consume standard input, emitting one or more result lines per command."""
    app = Application()
    for raw in sys.stdin:
        tokens = raw.strip().split()
        if not tokens:
            continue
        try:
            result = app.dispatch(tokens)
            if result is None:
                break
            print(result)
        except (LexError, DomainError) as err:
            print("ERR %s" % err.code)


if __name__ == "__main__":
    run()
