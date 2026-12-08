"""Quest entities, validation invariants, and integer difficulty scoring."""
from dataclasses import dataclass, replace

POWER_MIN, POWER_MAX = 0, 999
SKILL_MIN, SKILL_MAX = 0, 999
TIME_MIN, TIME_MAX = 1, 240
TIER_MIN, TIER_MAX = 1, 5
GRADES = ("EASY", "NORMAL", "HARD", "EPIC")


@dataclass
class Quest:
    """A registered quest with its immutable-id mutable attributes."""

    qid: str
    power: int = 0
    skill: int = 0
    time: int = 240
    tier: int = 1
    score: int = 0
    grade: str = "EASY"


def compute_score(power, skill, time_limit, tier):
    """Compute the exact non-negative difficulty score."""
    base = (power * 40 + skill * 30) // 100
    urgency = ((240 - time_limit) * 15) // 100
    tier_bonus = (tier - 1) * 40
    return base + urgency + tier_bonus


def grade_for(score):
    """Map a score to one of four inclusive difficulty bands."""
    if score <= 150:
        return "EASY"
    if score <= 350:
        return "NORMAL"
    if score <= 600:
        return "HARD"
    return "EPIC"


def build_quest(qid, power=0, skill=0, time_limit=240, tier=1):
    """Validate attributes and construct a fully derived quest."""
    if not (POWER_MIN <= power <= POWER_MAX):
        raise ValueError("BAD_ARG")
    if not (SKILL_MIN <= skill <= SKILL_MAX):
        raise ValueError("BAD_ARG")
    if not (TIME_MIN <= time_limit <= TIME_MAX):
        raise ValueError("BAD_ARG")
    if not (TIER_MIN <= tier <= TIER_MAX):
        raise ValueError("BAD_ARG")
    score = compute_score(power, skill, time_limit, tier)
    return Quest(qid, power, skill, time_limit, tier, score, grade_for(score))


def revise_quest(quest, power=None, skill=None, time_limit=None, tier=None):
    """Return a derived copy after applying only the supplied attributes."""
    power = quest.power if power is None else power
    skill = quest.skill if skill is None else skill
    time_limit = quest.time if time_limit is None else time_limit
    tier = quest.tier if tier is None else tier
    try:
        return build_quest(quest.qid, power, skill, time_limit, tier)
    except ValueError as exc:
        raise ValueError(str(exc)) from None


def clone_quest(quest):
    """Copy a quest value for journal storage."""
    return replace(quest)
