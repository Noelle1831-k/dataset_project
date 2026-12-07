"""Bounded transaction history and pre-mutation snapshot replay."""

from typing import Dict, List, Optional, Tuple

from domain import clone_enemies


class JournalLog:
    """Stores complete states; UNDO pops one or more recorded snapshots."""

    def __init__(self) -> None:
        self._snapshots: List[Dict[str, object]] = []

    def clear(self) -> None:
        self._snapshots = []

    def depth(self) -> int:
        return len(self._snapshots)

    def record(self, world: Dict[str, object],
               enemies: List[Dict[str, object]]) -> None:
        snapshot = {"world": dict(world), "enemies": clone_enemies(enemies)}
        self._snapshots.append(snapshot)

    def rollback(self, count: int) -> Optional[Tuple[Dict[str, object], List[Dict[str, object]]]]:
        if count < 1 or count > len(self._snapshots):
            return None
        chosen = None
        for _ in range(count):
            chosen = self._snapshots.pop()
        world = dict(chosen["world"])
        enemies = clone_enemies(chosen["enemies"])
        return world, enemies
