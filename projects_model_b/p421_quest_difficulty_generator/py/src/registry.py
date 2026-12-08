"""Indexed quest repository and aggregate counters."""
from domain import Quest, clone_quest


class Repository:
    """In-memory quest index keyed by canonical quest id."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Return the number of registered quests."""
        return len(self._items)

    def contains(self, qid):
        """Test whether an id is currently registered."""
        return qid in self._items

    def add(self, quest):
        """Insert a quest unless its id already exists."""
        if quest.qid in self._items:
            return False
        self._items[quest.qid] = clone_quest(quest)
        return True

    def get(self, qid):
        """Return a defensive copy of a quest, or None when absent."""
        quest = self._items.get(qid)
        return None if quest is None else clone_quest(quest)

    def replace(self, quest):
        """Replace an existing quest while preserving its id."""
        if quest.qid not in self._items:
            return False
        self._items[quest.qid] = clone_quest(quest)
        return True

    def remove(self, qid):
        """Remove and return a quest copy, or None when absent."""
        if qid not in self._items:
            return None
        return self._items.pop(qid)

    def all(self):
        """Return copies of every quest in stable insertion order."""
        return [clone_quest(quest) for quest in self._items.values()]

    def aggregate_counters(self):
        """Compute count, score total, and score range counters."""
        values = [quest.score for quest in self._items.values()]
        if not values:
            return {"count": 0, "total": 0, "min": 0, "max": 0}
        return {
            "count": len(values),
            "total": sum(values),
            "min": min(values),
            "max": max(values),
        }
