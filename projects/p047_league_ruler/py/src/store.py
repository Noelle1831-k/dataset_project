"""Entity containers and state initialization for a League Ruler league."""

from dataclasses import dataclass, field

MAX_TEAMS = 64
MAX_PLAYERS = 512
MAX_OPS = 2048


@dataclass
class Team:
    team_id: int
    name: str
    market: int
    fanbase: int
    played: int = 0
    won: int = 0
    drawn: int = 0
    lost: int = 0
    gf: int = 0
    ga: int = 0
    points: int = 0

    def goal_diff(self):
        return self.gf - self.ga


@dataclass
class Player:
    player_id: int
    team_id: int
    name: str
    role: str
    rating: int
    salary: int


@dataclass
class State:
    budget: int = 0
    base_budget: int = 0
    wage_cap: int = 0
    wage_bill: int = 0
    revenue: int = 0
    goals: int = 0
    matches: int = 0
    initialized: bool = False
    teams: dict = field(default_factory=dict)
    players: dict = field(default_factory=dict)


def blank_state(budget=0, wage_cap=0):
    return State(budget=budget, base_budget=budget, wage_cap=wage_cap, initialized=True)


def reset_runtime(state):
    """Clear entities and counters while preserving the INIT configuration."""
    state.wage_bill = 0
    state.revenue = 0
    state.goals = 0
    state.matches = 0
    state.teams.clear()
    state.players.clear()
    return state


def get_team(state, team_id):
    return state.teams.get(team_id)


def get_player(state, player_id):
    return state.players.get(player_id)
