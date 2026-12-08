"""Append-only transaction log with baseline replay support."""
from lexer import LexError


class JournalLog:
    """Stores canonical successful mutation commands after each INIT."""
    def __init__(self):
        self.budget = 0
        self.seats = 0
        self.events = []
        self.active = False

    def start(self, budget, seats):
        self.budget = budget
        self.seats = seats
        self.events = []
        self.active = True

    def record(self, tokens):
        self.events.append(list(tokens))

    def rollback(self, count):
        if not self.active:
            raise LexError("NO_INIT")
        if count < 1 or count > len(self.events):
            raise LexError("RANGE")
        del self.events[-count:]
        return len(self.events)

    def baseline(self):
        if not self.active:
            raise LexError("NO_INIT")
        return self.budget, self.seats
