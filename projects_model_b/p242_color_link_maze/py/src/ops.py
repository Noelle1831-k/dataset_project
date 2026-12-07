"""Stateful mutation operations and policy guards."""
from typing import List

from domain import adjacent, in_bounds, make_block, make_link, parse_color
from journal import Journal
from lexer import MAX_DIM, MAX_ID, lex_id, lex_int, lex_pos
from registry import Registry


class OperationEngine:
    """Applies INIT, PLACE, LINK and UNDO commands to a registry."""

    def __init__(self, registry: Registry, journal: Journal) -> None:
        self.registry = registry
        self.journal = journal

    def init(self, tokens: List[str]) -> List[str]:
        """Create or replace the maze after bounded-dimension checks."""
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        width = lex_int(tokens[1], 1, MAX_DIM)
        height = lex_int(tokens[2], 1, MAX_DIM)
        if width is None or height is None:
            return ["ERR RANGE"]
        self.registry.reset(width, height)
        self.journal.clear()
        return ["OK INIT W=%d H=%d" % (width, height)]

    def place(self, tokens: List[str]) -> List[str]:
        """Place a uniquely identified colored block in an empty cell."""
        if len(tokens) != 5:
            return ["ERR ARG_COUNT"]
        ident = lex_id(tokens[1])
        if ident is None:
            return ["ERR ID"]
        color = parse_color(tokens[2])
        if color is None:
            return ["ERR COLOR"]
        row, col = lex_pos(tokens[3]), lex_pos(tokens[4])
        if row is None or col is None:
            return ["ERR SYNTAX"]
        if in_bounds(row, col, self.registry.width, self.registry.height) is False:
            return ["ERR RANGE"]
        if self.registry.find(ident) is not None:
            return ["ERR DUP_ID"]
        if self.registry.occupied(row, col):
            return ["ERR OCCUPIED"]
        self.journal.record("PLACE", self.registry.snapshot())
        self.registry.add_block(make_block(ident, color, row, col))
        return ["OK PLACE id=%d color=%s cell=%d,%d" % (ident, tokens[2].upper(), row, col)]

    def link(self, tokens: List[str]) -> List[str]:
        """Connect two adjacent same-color blocks with one edge."""
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        first, second = lex_id(tokens[1]), lex_id(tokens[2])
        if first is None or second is None:
            return ["ERR ID"]
        a, b = self.registry.find(first), self.registry.find(second)
        if a is None or b is None:
            return ["ERR UNKNOWN_BLOCK"]
        if first == second:
            return ["ERR SELF_LINK"]
        if a.color != b.color:
            return ["ERR COLOR_MISMATCH"]
        if not adjacent(a, b):
            return ["ERR NOT_ADJACENT"]
        lo, hi = sorted((first, second))
        if self.registry.has_link(lo, hi):
            return ["ERR DUP_LINK"]
        self.journal.record("LINK", self.registry.snapshot())
        self.registry.add_link(make_link(lo, hi, a.color))
        return ["OK LINK a=%d b=%d color=%s" % (lo, hi, ("RED", "BLUE", "GREEN", "YELLOW")[a.color])]

    def undo(self) -> List[str]:
        """Restore the most recent mutation snapshot."""
        item = self.journal.undo()
        if item is None:
            return ["ERR EMPTY"]
        action, snapshot = item
        self.registry.restore(snapshot)
        return ["OK UNDO action=%s remaining=%d" % (action, self.journal.size())]
