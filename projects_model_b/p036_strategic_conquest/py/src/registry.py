"""Indexed repositories for provinces and armies with copyable state snapshots."""
from dataclasses import replace
from domain import Army, Province, build_province


class Registry:
    """Owns all mutable campaign entities and aggregate counters."""

    def __init__(self):
        self.initialized = False
        self.turn = 0
        self.provinces: dict[str, Province] = {}
        self.armies: dict[str, Army] = {}

    def create_world(self, count: int) -> None:
        """Replace the registry with a freshly numbered neutral map."""
        self.provinces = {f"P{i}": build_province(i) for i in range(1, count + 1)}
        self.armies = {}
        self.turn = 0
        self.initialized = True

    def add_army(self, aid: str, owner: str, strength: int) -> Army:
        """Insert one validated army and return its entity."""
        army = Army(aid, owner, strength, "reserve")
        self.armies[aid] = army
        return army

    def get_province(self, pid: str) -> Province | None:
        """Lookup a province by canonical identifier."""
        return self.provinces.get(pid)

    def get_army(self, aid: str) -> Army | None:
        """Lookup an army by canonical identifier."""
        return self.armies.get(aid)

    def remove_army(self, aid: str) -> None:
        """Drop a consumed army if it is present."""
        self.armies.pop(aid, None)

    def owner_names(self) -> list[str]:
        """Collect distinct non-neutral owners from provinces and armies."""
        names = {p.owner for p in self.provinces.values() if p.owner != "none"}
        names.update(a.owner for a in self.armies.values())
        return sorted(names)

    def snapshot(self) -> tuple:
        """Capture a deep-enough value snapshot for journal rollback."""
        provinces = {key: replace(value) for key, value in self.provinces.items()}
        armies = {key: replace(value) for key, value in self.armies.items()}
        return self.initialized, self.turn, provinces, armies

    def restore(self, state: tuple) -> None:
        """Restore a snapshot produced by this registry."""
        self.initialized, self.turn, provinces, armies = state
        self.provinces = {key: replace(value) for key, value in provinces.items()}
        self.armies = {key: replace(value) for key, value in armies.items()}

    def totals(self) -> tuple[int, int, int]:
        """Return province count, army count, and summed garrison."""
        garrison = sum(p.garrison for p in self.provinces.values())
        return len(self.provinces), len(self.armies), garrison
