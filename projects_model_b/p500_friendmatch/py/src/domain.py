"""FriendMatch entities, invariants, and compatibility arithmetic."""
from dataclasses import dataclass, replace

MIN_AGE = 18
MAX_AGE = 99
MAX_INTERESTS = 8
STATUS_ACTIVE = "ACTIVE"
STATUS_REMOVED = "REMOVED"


@dataclass
class Profile:
    """An immutable-by-convention member profile."""
    pid: str
    age: int
    city: str
    interests: tuple
    status: str = STATUS_ACTIVE


def build_profile(pid, age, city, interests):
    """Build a validated active profile or raise ValueError."""
    if len(pid) < 2 or len(pid) > 12:
        raise ValueError("BAD_ARG")
    if age < MIN_AGE or age > MAX_AGE:
        raise ValueError("BAD_ARG")
    if len(city) < 2 or len(city) > 12:
        raise ValueError("BAD_ARG")
    if len(interests) < 1 or len(interests) > MAX_INTERESTS:
        raise ValueError("BAD_ARG")
    return Profile(pid, age, city, tuple(interests), STATUS_ACTIVE)


def clone_profile(profile):
    """Copy a profile so journal snapshots are independent."""
    if profile is None:
        return None
    return replace(profile, interests=tuple(profile.interests))


def shared_count(left, right):
    """Return the number of shared canonical interests."""
    return len(set(left.interests).intersection(right.interests))


def compatibility(left, right):
    """Return (score, shared) using integer-only basis-point arithmetic."""
    shared = shared_count(left, right)
    union = len(set(left.interests).union(right.interests))
    interest_bp = (10000 * shared) // union if union else 0
    age_gap = abs(left.age - right.age)
    age_component = max(0, 3000 - 150 * age_gap)
    city_component = 1000 if left.city == right.city else 0
    score = (interest_bp * 60) // 100 + age_component + city_component
    return score, shared
