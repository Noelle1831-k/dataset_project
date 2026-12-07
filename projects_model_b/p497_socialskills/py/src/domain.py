"""Domain entities, skill ordering, and mutation invariants."""
from dataclasses import dataclass, field
from lexer import SKILLS, TRACKS, parse_skill, parse_track, parse_word

MAX_SCORE = 1000
MAX_PRACTICE = 100


@dataclass
class Member:
    """A learner and the four integer competency scores."""
    member_id: str
    name: str
    track: str
    skills: list = field(default_factory=lambda: [0, 0, 0, 0])
    goals: list = field(default_factory=lambda: [0, 0, 0, 0])
    sessions: int = 0

    def total(self):
        """Return the exact sum of all competency scores."""
        return sum(self.skills)

    def goal_active(self, index):
        """A zero target is intentionally indistinguishable from no goal."""
        return self.goals[index] > 0

    def achieved(self, index):
        """Check a goal without dividing or using floating point."""
        return self.goal_active(index) and self.skills[index] >= self.goals[index]


def skill_index(value):
    """Map a validated skill token to its stable array position."""
    return SKILLS.index(value)


def build_member(member_id, name, track):
    """Validate all entity fields before constructing a learner."""
    valid_id = parse_word(member_id)
    valid_name = parse_word(name)
    valid_track = parse_track(track)
    if valid_id is None or valid_name is None or valid_track is None:
        return None
    return Member(valid_id, valid_name, valid_track)


def goal_allowed(target):
    """Targets share the score ceiling and zero clears the goal."""
    return 0 <= target <= MAX_SCORE


def practice_allowed(member, index, points):
    """Reject overflow rather than silently clipping accumulated progress."""
    return 0 <= points <= MAX_PRACTICE and member.skills[index] + points <= MAX_SCORE


def canonical_skill(token):
    """Expose skill parsing for operation handlers."""
    return parse_skill(token)
