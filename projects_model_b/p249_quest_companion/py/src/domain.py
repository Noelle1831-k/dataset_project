"""Immutable quest entities, enums, score rules, and state invariants."""

from dataclasses import dataclass

ACTIVE = "ACTIVE"
PAUSED = "PAUSED"
COMPLETE = "COMPLETE"
STATUSES = (ACTIVE, PAUSED, COMPLETE)
CATEGORIES = ("COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION")
SORTS = ("id", "progress", "score", "difficulty")
ORDERS = ("asc", "desc")


class DomainError(Exception):
    """A domain rule violation with a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Quest:
    """One immutable quest checkpoint."""

    id: str
    name: str
    category: str
    difficulty: int
    objectives: int
    done: int
    status: str
    tags: tuple

    def progress(self):
        """Scaled completion in basis points, using floor division."""
        return (self.done * 10000) // self.objectives

    def score(self):
        """Difficulty-weighted activity score."""
        return self.difficulty * 1000 + self.progress()

    def tag_text(self):
        """Canonical comma-joined tags used by the renderer."""
        return ",".join(self.tags)


def tag_text(tags):
    """Render an empty tag collection as a dash."""
    return ",".join(tags) if tags else "-"


def canonical_status(done, objectives, requested=None):
    """Resolve status after a progress change, enforcing completion invariants."""
    if done == objectives:
        return COMPLETE
    if requested == COMPLETE:
        raise DomainError("STATE")
    if requested not in (None, ACTIVE, PAUSED):
        raise DomainError("ENUM")
    return requested or ACTIVE


def validate_quest(quest):
    """Re-check every invariant before a checkpoint is accepted."""
    if not (1 <= quest.difficulty <= 5):
        raise DomainError("RANGE")
    if not (1 <= quest.objectives <= 20):
        raise DomainError("RANGE")
    if not (0 <= quest.done <= quest.objectives):
        raise DomainError("RANGE")
    if quest.category not in CATEGORIES:
        raise DomainError("ENUM")
    if quest.status not in STATUSES:
        raise DomainError("ENUM")
    if quest.done == quest.objectives and quest.status != COMPLETE:
        raise DomainError("STATE")
    if quest.done < quest.objectives and quest.status == COMPLETE:
        raise DomainError("STATE")
    return quest
