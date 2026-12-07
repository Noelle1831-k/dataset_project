"""Domain entities, constants, and invariant-preserving constructors."""
from dataclasses import dataclass, field
from typing import Dict, List

ROLES = ("tank", "healer", "dps", "support")
ROLE_ORDER = {"tank": 0, "healer": 1, "dps": 2, "support": 3}
STATUSES = ("open", "active", "done")
STATUS_ORDER = {"active": 0, "open": 1, "done": 2}


@dataclass
class Member:
    member_id: str
    name: str
    role: str
    slot: int
    points: int = 0
    completed: int = 0


@dataclass
class Quest:
    quest_id: str
    title: str
    difficulty: int
    reward: int
    required: int
    progress: int = 0
    status: str = "open"
    team: List[str] = field(default_factory=list)


@dataclass
class State:
    initialized: bool = False
    party: str = ""
    capacity: int = 0
    tick: int = 0
    next_slot: int = 1
    members: Dict[str, Member] = field(default_factory=dict)
    quests: Dict[str, Quest] = field(default_factory=dict)


def build_member(member_id, name, role, slot):
    """Create a zeroed member entity."""
    return Member(member_id=member_id, name=name, role=role, slot=slot)


def build_quest(quest_id, title, difficulty, reward):
    """Create an open quest whose target scales with difficulty."""
    return Quest(quest_id=quest_id, title=title, difficulty=difficulty,
                 reward=reward, required=difficulty * 100)


def quest_pct(quest):
    """Return integer progress basis points in the closed range 0..10000."""
    if quest.required <= 0:
        return 0
    return max(0, min(10000, quest.progress * 10000 // quest.required))


def clone_state(state):
    """Deep-copy mutable state for journal snapshots."""
    members = {key: Member(value.member_id, value.name, value.role, value.slot,
                           value.points, value.completed)
               for key, value in state.members.items()}
    quests = {key: Quest(value.quest_id, value.title, value.difficulty,
                         value.reward, value.required, value.progress,
                         value.status, list(value.team))
              for key, value in state.quests.items()}
    return State(state.initialized, state.party, state.capacity, state.tick,
                 state.next_slot, members, quests)


def status_rank(status):
    """Map quest status to a stable report ordering rank."""
    return STATUS_ORDER.get(status, 99)
