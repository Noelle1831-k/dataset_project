"""Indexed quest repository with ordered scans and aggregate counters."""


class QuestRegistry:
    """Maintains current quests plus their insertion order."""

    def __init__(self):
        self._items = {}
        self._order = []

    def insert(self, quest):
        """Index a new quest; callers have already checked uniqueness."""
        if quest.id in self._items:
            raise ValueError("exists")
        self._items[quest.id] = quest
        self._order.append(quest.id)

    def get(self, quest_id):
        """Look up one quest or return None."""
        return self._items.get(quest_id)

    def has(self, quest_id):
        """Fast membership test used before registration."""
        return quest_id in self._items

    def replace(self, quest):
        """Replace the current immutable checkpoint for a known id."""
        if quest.id not in self._items:
            raise ValueError("missing")
        self._items[quest.id] = quest

    def all_quests(self):
        """Return quests in registration order."""
        return [self._items[key] for key in self._order]

    def size(self):
        """Number of currently indexed quests."""
        return len(self._order)

    def status_counts(self):
        """Count ACTIVE, PAUSED, and COMPLETE quests."""
        active = 0
        paused = 0
        complete = 0
        for quest in self.all_quests():
            if quest.status == "ACTIVE":
                active += 1
            elif quest.status == "PAUSED":
                paused += 1
            else:
                complete += 1
        return active, paused, complete

    def summary(self):
        """Compact domain-level aggregate used by higher layers."""
        quests = self.all_quests()
        total_done = sum(q.done for q in quests)
        total_objectives = sum(q.objectives for q in quests)
        return self.size(), total_done, total_objectives
