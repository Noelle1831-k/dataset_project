"""Bounded snapshot history and exact state rollback."""

from store import clone_aliens


class Snapshot:
    __slots__ = ("base", "energy", "ammo", "capacity", "aliens", "kills",
                 "breaches", "score", "over")

    def __init__(self, game):
        self.base = game.base
        self.energy = game.energy
        self.ammo = game.ammo
        self.capacity = game.capacity
        self.aliens = clone_aliens(game.aliens)
        self.kills = game.kills
        self.breaches = game.breaches
        self.score = game.score
        self.over = game.over


class UndoStack:
    def __init__(self, limit=32):
        self.limit = limit
        self.items = []

    def clear(self):
        self.items = []

    def capture(self, game):
        return Snapshot(game)

    def push(self, snapshot):
        self.items.append(snapshot)
        if len(self.items) > self.limit:
            del self.items[0]

    def undo(self, game):
        if not self.items:
            return False
        snapshot = self.items.pop()
        game.base = snapshot.base
        game.energy = snapshot.energy
        game.ammo = snapshot.ammo
        game.capacity = snapshot.capacity
        game.aliens = clone_aliens(snapshot.aliens)
        game.kills = snapshot.kills
        game.breaches = snapshot.breaches
        game.score = snapshot.score
        game.over = snapshot.over
        return True


def undo(game, stack):
    if not stack.undo(game):
        return "ERR HIST"
    return "OK UNDO depth=%d" % len(stack.items)
