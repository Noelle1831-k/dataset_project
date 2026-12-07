"""Learner entity, status constants and scoring invariants."""
from dataclasses import dataclass

ACTIVE = "active"
PAUSED = "paused"
STATUSES = (ACTIVE, PAUSED)
GOAL_MET = "GOAL_MET"
GOAL_HALF = "GOAL_HALF"


@dataclass
class Learner:
    """A learner and all accumulated study counters."""
    learner_id: str
    name: str
    target: int
    status: str = ACTIVE
    sessions: int = 0
    minutes: int = 0
    vocab: int = 0
    grammar: int = 0

    def progress_bps(self):
        """Return exact capped goal progress in basis points."""
        if self.target <= 0:
            return 10000
        return min(10000, (self.minutes * 10000) // self.target)

    def mastery_bps(self):
        """Return the capped integer mastery score."""
        raw = (self.vocab * 30 + self.grammar * 50 + self.minutes * 8) // 10
        return min(10000, raw)


def clone_learner(learner):
    """Create an independent entity snapshot."""
    if learner is None:
        return None
    return Learner(
        learner_id=learner.learner_id,
        name=learner.name,
        target=learner.target,
        status=learner.status,
        sessions=learner.sessions,
        minutes=learner.minutes,
        vocab=learner.vocab,
        grammar=learner.grammar,
    )


def valid_status(value):
    """Check whether a status token is a known mode."""
    return value in STATUSES


def alert_for(learner):
    """Classify the learner's dashboard alert."""
    if learner.status == PAUSED:
        return "paused"
    progress = learner.progress_bps()
    if progress >= 10000:
        return "complete"
    if progress < 5000:
        return "behind"
    return "ontrack"


def crossing_alert(before, after):
    """Return a milestone code when a log crosses a goal threshold."""
    old = before.progress_bps()
    new = after.progress_bps()
    if new >= 10000 and old < 10000:
        return GOAL_MET
    if new >= 5000 and old < 5000:
        return GOAL_HALF
    return None
