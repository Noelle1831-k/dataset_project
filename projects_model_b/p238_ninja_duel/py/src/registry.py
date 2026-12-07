"""Indexed repository of ninjas, active duels and aggregate counters."""
from typing import Dict, List, Optional

from domain import MAX_NINJAS, STATUS_READY, Ninja


class Registry:
    """Map-backed ninja store with deterministic ordering helpers."""

    def __init__(self) -> None:
        self.ninjas: Dict[str, Ninja] = {}
        self.duels: List[dict] = []

    def add(self, ninja: Ninja) -> bool:
        if len(self.ninjas) >= MAX_NINJAS:
            return False
        self.ninjas[ninja.id] = ninja
        return True

    def get(self, ident: str) -> Optional[Ninja]:
        return self.ninjas.get(ident)

    def all(self) -> List[Ninja]:
        return sorted(self.ninjas.values(), key=lambda n: n.id)

    def find_duel(self, ident: str) -> Optional[dict]:
        for duel in self.duels:
            if duel["a"] == ident or duel["b"] == ident:
                return duel
        return None

    def close_duel(self, ident: str) -> None:
        self.duels = [d for d in self.duels if d["a"] != ident and d["b"] != ident]

    def count_status(self, status: str) -> int:
        return sum(1 for n in self.ninjas.values() if n.status == status)

    def total_wins(self) -> int:
        return sum(n.wins for n in self.ninjas.values())

    def clone(self) -> dict:
        return {"ninjas": [n.clone() for n in self.all()],
                "duels": [dict(d) for d in self.duels]}

    def restore(self, state: dict) -> None:
        self.ninjas = {n.id: n.clone() for n in state["ninjas"]}
        self.duels = [dict(d) for d in state["duels"]]


def ready_capacity(reg: Registry) -> int:
    return sum(1 for n in reg.ninjas.values() if n.status == STATUS_READY)
