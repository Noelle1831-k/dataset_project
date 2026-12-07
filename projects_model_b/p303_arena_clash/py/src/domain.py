"""Arena domain entities, hero modifiers and scoring invariants."""
from dataclasses import dataclass

HEROES = ("blade", "guard", "scout")
TEAMS = ("red", "blue")
ACTIVE = "ACTIVE"
DOWN = "DOWN"
MAX_DAMAGE = 50


@dataclass
class Counters:
    total_registered: int = 0
    total_removed: int = 0
    total_strikes: int = 0
    total_damage: int = 0
    knockouts: int = 0


@dataclass
class Player:
    hero: str
    team: str
    attack: int
    defense: int
    max_hp: int
    pid: str = ""
    hp: int = 0
    status: str = ACTIVE
    wins: int = 0
    losses: int = 0
    damage: int = 0

    def score(self):
        """Integer combat score; remaining hp rewards survival."""
        return self.wins * 1000 + self.damage * 10 + self.hp

    def clone(self):
        """Copy mutable player state for journal snapshots."""
        return Player(self.hero, self.team, self.attack, self.defense,
                      self.max_hp, self.pid, self.hp, self.status,
                      self.wins, self.losses, self.damage)


def build_player(pid, hero, team, atk, defense):
    """Construct a validated combatant with deterministic hero bonuses."""
    bonus_atk = 2 if hero == "blade" else 0
    bonus_def = 2 if hero == "guard" else 0
    bonus_hp = 10 if hero == "scout" else 0
    attack = atk + bonus_atk
    armor = defense + bonus_def
    max_hp = 100 + defense * 5 + bonus_hp
    return Player(hero, team, attack, armor, max_hp, pid, max_hp)
