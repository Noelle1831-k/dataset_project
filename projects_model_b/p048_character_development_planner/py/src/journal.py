"""Per-character mutation journal supporting snapshot replay."""


class JournalLog:
    """LIFO snapshot stacks, one per character id."""

    __slots__ = ("stacks", "pushes", "replays")

    def __init__(self):
        self.stacks = {}
        self.pushes = 0
        self.replays = 0

    def record(self, cid, snapshot):
        """Push the pre-mutation image of a character."""
        stack = self.stacks.get(cid)
        if stack is None:
            stack = []
            self.stacks[cid] = stack
        stack.append(snapshot)
        self.pushes += 1

    def replay(self, cid):
        """Pop the newest snapshot, returning None when the journal is dry."""
        stack = self.stacks.get(cid)
        if not stack:
            return None
        self.replays += 1
        return stack.pop()

    def depth(self, cid):
        stack = self.stacks.get(cid)
        return len(stack) if stack else 0

    def total_depth(self):
        """Sum of stacked snapshots across the whole roster."""
        total = 0
        for stack in self.stacks.values():
            total += len(stack)
        return total

    def busiest(self):
        """Character id holding the deepest journal, or None when empty."""
        best_id = None
        best_depth = 0
        for cid in sorted(self.stacks):
            stack = self.stacks[cid]
            if len(stack) > best_depth:
                best_depth = len(stack)
                best_id = cid
        return best_id
