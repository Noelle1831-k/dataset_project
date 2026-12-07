"""Mission entities, constants, strike arithmetic, and invariants."""

from dataclasses import dataclass

ACTIVE = "active"
FAILED = "failed"
COMPLETED = "completed"
ELIMINATED = "eliminated"

MAX_AGENTS = 128
MAX_TARGETS = 128


@dataclass
class Mission:
    """A single infiltration scenario and its mutable counters."""

    mission_id: str
    security: int
    alert_limit: int
    turn_limit: int
    alert: int = 0
    turn: int = 0
    silent_hits: int = 0
    status: str = ACTIVE


@dataclass
class Agent:
    """An assassin with persistent performance counters."""

    agent_id: str
    stealth: int
    skill: int
    strikes: int = 0
    detections: int = 0
    score: int = 0


@dataclass
class Target:
    """A guarded objective that can be eliminated once."""

    target_id: str
    guard: int
    value: int
    active: bool = True


def make_mission(mission_id, security, alert_limit, turn_limit):
    """Build a validated mission aggregate."""
    return Mission(mission_id, security, alert_limit, turn_limit)


def make_agent(agent_id, stealth, skill):
    """Build an agent with zeroed counters."""
    return Agent(agent_id, stealth, skill)


def make_target(target_id, guard, value):
    """Build an active target with its guard strength and reward."""
    return Target(target_id, guard, value, True)


def attack_rating(agent):
    """Scaled infiltration power contributed by the agent."""
    return agent.skill * 3 + agent.stealth + 100


def defense_rating(target, mission):
    """Scaled resistance contributed by the target and base security."""
    return target.guard * 2 + mission.security


def is_success(agent, target, mission):
    """A strike lands exactly at or above the defense rating."""
    return attack_rating(agent) >= defense_rating(target, mission)


def is_silent(agent, target, mission):
    """A margin of 250 or more keeps the strike silent."""
    return attack_rating(agent) >= defense_rating(target, mission) + 250


def exposure_for(agent, target, mission):
    """Return deterministic alert growth for the strike outcome."""
    if not is_success(agent, target, mission):
        return 300
    if is_silent(agent, target, mission):
        return max(0, 80 - agent.stealth // 20)
    return 180


def points_for(target, silent):
    """Reward value plus an exact silent-strike premium."""
    return target.value * 100 + (300 if silent else 100)


def resolve_status(mission, active_targets):
    """Apply failure priority before completion and otherwise stay active."""
    if mission.alert > mission.alert_limit or mission.turn > mission.turn_limit:
        return FAILED
    if active_targets == 0:
        return COMPLETED
    return ACTIVE
