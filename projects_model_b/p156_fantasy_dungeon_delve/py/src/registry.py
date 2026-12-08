"""Indexed dungeon repository, lookups and aggregate counters."""
from domain import Dungeon


class Registry:
    """Insertion-ordered store keyed on the dungeon identifier."""

    def __init__(self):
        self.items = {}
        self.order = []

    def exists(self, ident):
        """Presence check without creating an entry."""
        return ident in self.items

    def get(self, ident):
        """Lookup returning None when absent."""
        return self.items.get(ident)

    def add(self, dungeon):
        """Register a new dungeon; False when the id is taken."""
        if dungeon.ident in self.items:
            return False
        self.items[dungeon.ident] = dungeon
        self.order.append(dungeon.ident)
        return True

    def count(self):
        """Total number of registered dungeons."""
        return len(self.items)

    def all_dungeons(self):
        """Dungeons in insertion order."""
        out = []
        for ident in self.order:
            item = self.items.get(ident)
            if item is not None:
                out.append(item)
        return out

    def sum_runs(self):
        """Global delve counter."""
        total = 0
        for item in self.items.values():
            total += item.runs
        return total

    def sum_cleared(self):
        """Global cleared-room counter."""
        total = 0
        for item in self.items.values():
            total += item.total_cleared
        return total

    def leader(self):
        """Highest last_score; ties resolved by smallest identifier."""
        best = None
        best_score = 0
        for item in self.all_dungeons():
            if item.runs == 0:
                continue
            if best is None:
                best = item
                best_score = item.last_score
            elif item.last_score > best_score:
                best = item
                best_score = item.last_score
            elif item.last_score == best_score and item.ident < best.ident:
                best = item
                best_score = item.last_score
        return best

    def scored(self):
        """Dungeons that already completed at least one delve."""
        out = []
        for item in self.all_dungeons():
            if item.runs > 0:
                out.append(item)
        return out
