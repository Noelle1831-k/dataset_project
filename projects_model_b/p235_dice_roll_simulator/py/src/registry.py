"""Indexed roll repository with ordered history and aggregate counters."""
from domain import build_roll

class Registry:
    """Roll table keyed by monotonically assigned roll id."""

    def __init__(self):
        self.rolls = {}
        self.order = []
        self.next_id = 1

    def insert(self, values):
        """Append a freshly generated dice list and return its record."""
        record = build_roll(self.next_id, values)
        self.rolls[record["id"]] = record
        self.order.append(record["id"])
        self.next_id += 1
        return record

    def get(self, roll_id):
        """Look up a roll by id, or None when absent."""
        return self.rolls.get(roll_id)

    def remove(self, roll_id):
        """Drop a roll from the index and history; returns the record."""
        record = self.rolls.pop(roll_id, None)
        if record is not None:
            self.order.remove(roll_id)
        return record

    def size(self):
        """Number of live rolls."""
        return len(self.order)

    def last(self):
        """Newest live roll, or None for an empty table."""
        return self.rolls[self.order[-1]] if self.order else None

    def all_rolls(self):
        """Rolls in insertion order."""
        return [self.rolls[roll_id] for roll_id in self.order]

    def sums(self):
        """Sums of every live roll in insertion order."""
        return [self.rolls[roll_id]["sum"] for roll_id in self.order]

    def totals(self):
        """Aggregate (count, score total) counters for reporting."""
        count = 0
        score_total = 0
        for roll_id in self.order:
            count += 1
            score_total += self.rolls[roll_id]["score"]
        return count, score_total
