"""Indexed in-memory quest repository and aggregate counters."""

from typing import Dict, Iterable, List, Optional

from domain import Quest, TIERS


class Registry:
    """A dictionary-backed entity store with deterministic iteration helpers."""

    def __init__(self) -> None:
        self._items: Dict[str, Quest] = {}

    def count(self) -> int:
        """Return the number of currently registered quests."""
        return len(self._items)

    def get(self, qid: str) -> Optional[Quest]:
        """Look up a quest by id without raising."""
        return self._items.get(qid)

    def contains(self, qid: str) -> bool:
        """Report whether an identifier is occupied."""
        return qid in self._items

    def put(self, quest: Quest) -> None:
        """Insert or replace a quest in the index."""
        self._items[quest.qid] = quest

    def delete(self, qid: str) -> bool:
        """Remove a quest and report whether it existed."""
        if qid not in self._items:
            return False
        del self._items[qid]
        return True

    def quests(self) -> List[Quest]:
        """Return quests sorted by identifier for stable scans."""
        return [self._items[key] for key in sorted(self._items)]

    def tier_counts(self) -> List[int]:
        """Count every canonical tier in declaration order."""
        counts = [0 for _ in TIERS]
        for quest in self._items.values():
            counts[TIERS.index(quest.tier())] += 1
        return counts

    def replace_all(self, quests: Iterable[Quest]) -> None:
        """Rebuild the index, used by tests and journal restoration."""
        self._items = {}
        for quest in quests:
            self.put(quest)
