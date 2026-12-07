"""Domain entities, status constants, and integer-only policy calculations."""
from dataclasses import dataclass

SPORTS = {"running", "soccer", "basketball", "swimming", "cycling", "tennis"}
OPEN = "open"
REHAB = "rehab"
CLEARED = "cleared"


@dataclass
class Athlete:
    athlete_id: str
    sport: str
    readiness: int
    name: str = ""


@dataclass
class Episode:
    episode_id: str
    athlete_id: str
    injury: str
    severity: int
    days: int
    progress: int = 0


def is_token(value):
    """Accept short ASCII letters, digits, and underscores only."""
    if len(value) == 0 or len(value) > 16:
        return False
    for char in value:
        if not (("a" <= char <= "z") or ("A" <= char <= "Z") or
                ("0" <= char <= "9") or char == "_"):
            return False
    return True


def status_for(progress):
    """Map progress to the public recovery status."""
    if progress <= 0:
        return OPEN
    if progress >= 100:
        return CLEARED
    return REHAB


def episode_penalty(episode):
    """Penalty contributed by one uncleared episode."""
    penalty = episode.severity * 4 + episode.days // 30
    if episode.progress < 50:
        penalty += 2
    return penalty


def prevention_score(athlete, episodes):
    """Clamp readiness minus injury penalties into a 0..100 score."""
    penalties = 0
    for episode in episodes:
        if episode.athlete_id == athlete.athlete_id and status_for(episode.progress) != CLEARED:
            penalties += episode_penalty(episode)
    score = athlete.readiness - penalties
    return max(0, min(100, score))


def advice_for(score, active_count):
    """Choose a deterministic warm-up advisory band."""
    if score < 50 or active_count >= 2:
        return "CLINICAL"
    if score < 70:
        return "MOBILITY"
    return "DYNAMIC"
