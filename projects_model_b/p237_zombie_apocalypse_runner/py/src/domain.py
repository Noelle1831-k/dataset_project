"""Domain entities, class profiles and invariant checks for the apocalypse sim."""
from dataclasses import dataclass

STATUS_ACTIVE = "ACTIVE"
STATUS_DOWNED = "DOWNED"
STATUS_EXTRACTED = "EXTRACTED"

SAFE_DISTANCE = 240
HEALTH_CAP = 100
STAMINA_CAP = 64
SUPPLY_CAP = 999

CLASS_PROFILE = {
    "TRACEUR": {"pace": 2, "evade": 3, "weapon": 0, "supply": 0},
    "GUNNER": {"pace": 0, "evade": 1, "weapon": 3, "supply": 0},
    "MEDIC": {"pace": 1, "evade": 2, "weapon": 1, "supply": 0},
    "SCAV": {"pace": 1, "evade": 2, "weapon": 0, "supply": 2},
}


@dataclass
class Runner:
    """One survivor tracked by the simulation."""

    rid: str
    archetype: str
    pace: int
    health: int
    stamina: int
    supplies: int
    distance: int = 0
    kills: int = 0
    status: str = STATUS_ACTIVE
    score: int = 0


def profile_of(runner):
    """Class profile for a runner, always defined for valid classes."""
    return CLASS_PROFILE[runner.archetype]


def score_of(runner):
    """Integer score with extraction bonus and downed halving."""
    total = runner.distance * 2 + runner.kills * 25 + runner.supplies * 3 + runner.health
    if runner.status == STATUS_EXTRACTED:
        total += 300
    elif runner.status == STATUS_DOWNED:
        total //= 2
    return total


def refresh_runner(runner):
    """Re-derive status invariants and cache the score."""
    if runner.health <= 0:
        runner.health = 0
        runner.stamina = 0
        runner.status = STATUS_DOWNED
    elif runner.distance >= SAFE_DISTANCE:
        runner.status = STATUS_EXTRACTED
    else:
        runner.status = STATUS_ACTIVE
    runner.score = score_of(runner)
    return runner


def build_runner(rid, archetype, pace, health):
    """Construct a fully initialized runner from validated arguments."""
    profile = CLASS_PROFILE[archetype]
    runner = Runner(
        rid=rid,
        archetype=archetype,
        pace=pace,
        health=health,
        stamina=min(STAMINA_CAP, 24 + pace * 2),
        supplies=4 + profile["supply"],
    )
    return refresh_runner(runner)


def clone_runner(runner):
    """Detached copy used by journal snapshots."""
    return Runner(
        rid=runner.rid,
        archetype=runner.archetype,
        pace=runner.pace,
        health=runner.health,
        stamina=runner.stamina,
        supplies=runner.supplies,
        distance=runner.distance,
        kills=runner.kills,
        status=runner.status,
        score=runner.score,
    )


def is_active(runner):
    """Guard used by tick and combat policies."""
    return runner.status == STATUS_ACTIVE
