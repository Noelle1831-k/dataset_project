"""Board-game challenge entities, vocabularies and invariant checks."""
from dataclasses import dataclass, field

BOARDS = ("ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE")
MISSION_KINDS = ("SURVIVE", "COLLECT", "CONQUER", "ESCORT", "DEFEND")
TIERS = ("BROKEN", "FRAGILE", "BALANCED", "STRONG", "ELITE")
MAX_MISSIONS = 8
MIN_PLAYERS, MAX_PLAYERS = 2, 6
MIN_DIFFICULTY, MAX_DIFFICULTY = 1, 5
MAX_RESOURCES = 9999


@dataclass
class Mission:
    """One named objective attached to a challenge."""
    name: str
    kind: str
    target: int


@dataclass
class Challenge:
    """Aggregate root for a user-authored scenario."""
    cid: str
    board: str
    players: int
    difficulty: int
    resources: int
    missions: list = field(default_factory=list)

    def targets(self):
        """Total objective weight across all missions."""
        total = 0
        for mission in self.missions:
            total += mission.target
        return total

    def mission_count(self):
        return len(self.missions)

    def copy(self):
        """Deep enough copy for journal snapshots."""
        copied = []
        for mission in self.missions:
            copied.append(Mission(mission.name, mission.kind, mission.target))
        return Challenge(self.cid, self.board, self.players,
                         self.difficulty, self.resources, copied)


def build(cid, board, players, difficulty, resources):
    """Build a challenge after all scalar bounds have been checked."""
    return Challenge(cid, board, players, difficulty, resources, [])


def set_config(challenge, key, value):
    """Apply one whitelisted mutable configuration field."""
    if key == "players":
        challenge.players = value
    elif key == "difficulty":
        challenge.difficulty = value
    elif key == "resources":
        challenge.resources = value
    elif key == "board":
        challenge.board = value
        return ""
    return ""


def attach(challenge, name, kind, target):
    """Attach a mission or report a duplicate / capacity error."""
    if len(challenge.missions) >= MAX_MISSIONS:
        return "LIMIT"
    for mission in challenge.missions:
        if mission.name == name:
            return "DUPLICATE"
    challenge.missions.append(Mission(name, kind, target))
    return ""


def valid_state(challenge):
    """Invariant guard used by snapshot restore and ranking."""
    if challenge.board not in BOARDS:
        return False
    if challenge.players < MIN_PLAYERS or challenge.players > MAX_PLAYERS:
        return False
    if challenge.difficulty < MIN_DIFFICULTY or challenge.difficulty > MAX_DIFFICULTY:
        return False
    if challenge.resources < 0 or challenge.resources > MAX_RESOURCES:
        return False
    return len(challenge.missions) <= MAX_MISSIONS
