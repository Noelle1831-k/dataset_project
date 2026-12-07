"""Arena domain entities, weapon templates and immutable snapshot helpers."""

from dataclasses import dataclass, replace

ALIVE = "alive"
DOWN = "down"
TEAMS = ("red", "blue")
WEAPONS = {
    "rifle": {"max_hp": 100, "atk": 18, "armor": 6, "credits": 60},
    "shotgun": {"max_hp": 90, "atk": 24, "armor": 4, "credits": 55},
    "sniper": {"max_hp": 80, "atk": 30, "armor": 2, "credits": 50},
}
MAX_PLAYERS = 48
MAX_ATK = 60
MAX_ARMOR = 40


@dataclass
class Player:
    """Mutable combatant record; snapshots use copies, never references."""

    id: int
    name: str
    team: str
    weapon: str
    max_hp: int
    hp: int
    atk: int
    armor: int
    status: str
    score: int
    kills: int
    credits: int


def build_player(pid, name, team, weapon):
    """Build a fresh alive combatant from its deterministic weapon template."""
    spec = WEAPONS[weapon]
    return Player(
        id=pid,
        name=name,
        team=team,
        weapon=weapon,
        max_hp=spec["max_hp"],
        hp=spec["max_hp"],
        atk=spec["atk"],
        armor=spec["armor"],
        status=ALIVE,
        score=0,
        kills=0,
        credits=spec["credits"],
    )


def clone_player(player):
    """Copy a player so journal frames remain independent of live mutations."""
    return replace(player)


def clone_roster(players):
    """Copy an id-keyed roster into an independent snapshot dictionary."""
    return {pid: clone_player(player) for pid, player in players.items()}


def is_alive(player):
    """Single source of truth for the life-state predicate."""
    return player is not None and player.status == ALIVE


def mark_downed(player):
    """Apply the terminal hit-point and status transition in place."""
    player.hp = 0
    player.status = DOWN
