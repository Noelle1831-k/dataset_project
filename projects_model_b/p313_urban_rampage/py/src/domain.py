"""Domain entities, caps and invariant helpers for Urban Rampage."""

from dataclasses import dataclass

MIN_STAT = 1
MAX_STAT = 10
MAX_WEAPON = 5
MAX_HEAT = 99
HEAT_ALERT = 40
HEAT_LOCKDOWN = 60
MAX_DISTRICTS = 12
MAX_BUDGET = 9999
TRACKS = ("skill", "stealth", "weapon")
TRACK_CAP = {"skill": MAX_STAT, "stealth": MAX_STAT, "weapon": MAX_WEAPON}
UPGRADE_COST = {"skill": 9, "stealth": 7, "weapon": 12}


@dataclass
class Vigilante:
    """A recruitable vigilante with combat tracks and campaign tallies."""

    vid: str
    skill: int
    stealth: int
    weapon: int = 0
    score: int = 0
    captures: int = 0
    deployments: int = 0
    heat: int = 0

    def effective(self):
        """Combined combat power used by deployment resolution."""
        return self.skill * 3 + self.stealth * 2 + self.weapon * 5

    def status(self):
        """Heat-derived readiness label."""
        if self.heat >= HEAT_LOCKDOWN:
            return "LOCKDOWN"
        if self.heat >= HEAT_ALERT:
            return "ALERT"
        return "CLEAR"

    def alert_label(self):
        """Short alert token emitted by DEPLOY."""
        return "HIGH" if self.heat >= HEAT_ALERT else "LOW"

    def add_heat(self, amount):
        """Raise heat without exceeding the published cap."""
        self.heat = min(MAX_HEAT, self.heat + amount)

    def add_score(self, amount):
        """Adjust score with a hard non-negative floor."""
        self.score = max(0, self.score + amount)


@dataclass
class Campaign:
    """Global campaign configuration and turn counter."""

    districts: int
    budget: int
    turn: int = 0
    initialized: bool = False


def build_campaign(districts, budget):
    """Construct an initialized campaign from validated integers."""
    return Campaign(districts=districts, budget=budget, turn=0, initialized=True)


def build_vigilante(vid, skill, stealth):
    """Construct a fresh vigilante with zeroed tallies."""
    return Vigilante(vid=vid, skill=skill, stealth=stealth)


def track_value(vig, track):
    """Read a mutable track through its canonical name."""
    if track == "skill":
        return vig.skill
    if track == "stealth":
        return vig.stealth
    return vig.weapon


def set_track(vig, track, value):
    """Write a mutable track after cap validation."""
    if track == "skill":
        vig.skill = value
    elif track == "stealth":
        vig.stealth = value
    else:
        vig.weapon = value
