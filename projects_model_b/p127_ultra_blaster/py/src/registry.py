"""Indexed enemy repository with deterministic aggregate counters."""

from typing import Dict, List, Optional

from domain import clone_enemies


class Registry:
    """Owns enemy records and keeps id lookup constant-time."""

    def __init__(self) -> None:
        self._items: Dict[str, Dict[str, object]] = {}

    def reset(self) -> None:
        self._items = {}

    def add(self, enemy: Dict[str, object]) -> bool:
        identifier = str(enemy["id"])
        if identifier in self._items:
            return False
        self._items[identifier] = dict(enemy)
        return True

    def get(self, identifier: str) -> Optional[Dict[str, object]]:
        return self._items.get(identifier)

    def contains(self, identifier: str) -> bool:
        return identifier in self._items

    def ordered(self) -> List[Dict[str, object]]:
        return [self._items[key] for key in sorted(self._items)]

    def size(self) -> int:
        return len(self._items)

    def alive_count(self) -> int:
        total = 0
        for enemy in self._items.values():
            if int(enemy["hull"]) > 0:
                total += 1
        return total

    def destroyed_count(self) -> int:
        return self.size() - self.alive_count()

    def snapshot(self) -> List[Dict[str, object]]:
        return clone_enemies(self.ordered())

    def restore(self, enemies: List[Dict[str, object]]) -> None:
        self.reset()
        for enemy in enemies:
            self._items[str(enemy["id"])] = dict(enemy)
