"""Resort entities, status constants, and state snapshots."""
from dataclasses import dataclass

KINDS = ("hotel", "restaurant", "sport", "spa")
OPEN = "OPEN"
TARGET = "TARGET"


@dataclass
class Facility:
    """A constructed resort amenity."""
    fid: str
    kind: str
    cost: int
    appeal: int
    capacity: int

    def clone(self):
        """Return a detached facility copy for journal snapshots."""
        return Facility(self.fid, self.kind, self.cost, self.appeal, self.capacity)


@dataclass
class State:
    """Aggregate resort economy and simulation counters."""
    budget: int = 0
    target: int = 0
    reputation: int = 0
    ticks: int = 0
    guests: int = 0
    revenue: int = 0

    def status(self):
        """Return the reputation goal state."""
        return TARGET if self.target > 0 and self.reputation >= self.target else OPEN


def make_facility(fid, kind, cost, appeal, capacity):
    """Build a facility after lexer-level range checks."""
    return Facility(fid, kind, cost, appeal, capacity)


def capture(state, registry):
    """Create a deep snapshot dictionary shared with the journal."""
    return {
        "budget": state.budget, "target": state.target,
        "reputation": state.reputation, "ticks": state.ticks,
        "guests": state.guests, "revenue": state.revenue,
        "facilities": [item.clone() for item in registry.all()],
    }


def restore(snapshot):
    """Rehydrate a State and facility list from a snapshot."""
    state = State(snapshot["budget"], snapshot["target"], snapshot["reputation"],
                  snapshot["ticks"], snapshot["guests"], snapshot["revenue"])
    facilities = [item.clone() for item in snapshot["facilities"]]
    return state, facilities
