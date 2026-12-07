"""Quest entities, canonical status names and difficulty invariants."""

from dataclasses import dataclass, replace
from typing import Optional, Tuple

EASY = "EASY"
MODERATE = "MODERATE"
HARD = "HARD"
SEVERE = "SEVERE"
LEGENDARY = "LEGENDARY"
TIERS = (EASY, MODERATE, HARD, SEVERE, LEGENDARY)
READY = "READY"
PREPARE = "PREPARE"
DEFER = "DEFER"


@dataclass
class Quest:
    """Mutable quest parameters with a derived, integer-only difficulty score."""

    qid: str
    base: int
    enemy: int
    skills: int
    minutes: int
    risk: int

    def score(self) -> int:
        """Compute the exact difficulty score from current parameters."""
        urgency = max(0, 720 - self.minutes) * 2
        return self.base * 10 + self.enemy * 3 + self.skills * 90 + self.risk * 2 + urgency

    def tier(self) -> str:
        """Map the score to one of five stable difficulty tiers."""
        value = self.score()
        if value < 1500:
            return EASY
        if value < 3000:
            return MODERATE
        if value < 4500:
            return HARD
        if value < 6000:
            return SEVERE
        return LEGENDARY

    def advice(self) -> str:
        """Translate difficulty into a player readiness recommendation."""
        value = self.score()
        if value < 3000:
            return READY
        if value < 5000:
            return PREPARE
        return DEFER

    def with_dynamic(self, enemy: int, skills: int, minutes: int) -> "Quest":
        """Return a copy whose encounter parameters have been replaced."""
        return replace(self, enemy=enemy, skills=skills, minutes=minutes)


def build_quest(qid: str, base: int, enemy: int, skills: int,
                minutes: int, risk: int) -> Tuple[Optional[Quest], bool]:
    """Validate all integer invariants and build a quest, or report failure."""
    valid = (1 <= base <= 100 and 0 <= enemy <= 1000 and
             0 <= skills <= 10 and 1 <= minutes <= 1440 and 0 <= risk <= 100)
    if not valid:
        return None, False
    return Quest(qid, base, enemy, skills, minutes, risk), True
