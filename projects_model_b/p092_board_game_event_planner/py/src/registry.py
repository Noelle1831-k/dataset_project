"""Indexed repositories and lookup helpers for events and games."""
from domain import DomainError


class Repository:
    """Owns the mutable catalog and event index for one engine run."""

    def __init__(self):
        self.events = {}
        self.games = {}
        self._sequence = 0

    def add_event(self, event):
        if event.event_id in self.events:
            raise DomainError("DUPLICATE")
        self.events[event.event_id] = event

    def add_game(self, game):
        if game.game_id in self.games:
            raise DomainError("DUPLICATE")
        self.games[game.game_id] = game

    def event(self, event_id):
        found = self.events.get(event_id)
        if found is None:
            raise DomainError("NOT_FOUND")
        return found

    def game(self, game_id):
        found = self.games.get(game_id)
        if found is None:
            raise DomainError("NOT_FOUND")
        return found

    def next_sequence(self):
        self._sequence += 1
        return self._sequence

    def counts(self):
        return len(self.events), len(self.games)
