"""Domain entities, mode constants and invariant checks for the referee engine."""
from dataclasses import dataclass, field

MODE_LENIENT = "LENIENT"
MODE_STANDARD = "STANDARD"
MODE_STRICT = "STRICT"
MODES = (MODE_LENIENT, MODE_STANDARD, MODE_STRICT)
MODE_WEIGHT = {MODE_LENIENT: 1, MODE_STANDARD: 2, MODE_STRICT: 3}

FLAG_KINDS = {"FOUL": 60, "OFFSIDE": 40, "CARD": 225, "TIME": 30, "GOAL": 0}
DISC_MIN = 0
DISC_MAX = 10000
CARDS_THRESHOLD = 3
ALERT_THRESHOLD = 5000
CARD_ESCALATION = 900


@dataclass
class Team:
    """One side of the match with its discipline tallies."""
    ident: str
    goals: int = 0
    discipline: int = 0
    cards: int = 0
    fouls: int = 0
    offsides: int = 0
    times: int = 0

    def clamp(self):
        """Keep discipline inside the basis-point band."""
        if self.discipline < DISC_MIN:
            self.discipline = DISC_MIN
        if self.discipline > DISC_MAX:
            self.discipline = DISC_MAX


@dataclass
class Match:
    """Mutable match state owned by the operation engine."""
    home: str
    away: str
    mode: str
    tick: int = 0
    alerts: int = 0
    flags: int = 0
    fouls: int = 0
    cards: int = 0
    goals: int = 0
    teams: dict = field(default_factory=dict)

    def ids(self):
        """Return both team identifiers in declaration order."""
        return [self.home, self.away]

    def snapshot(self):
        """Flatten state into a plain dict for journal rollback."""
        return {
            "tick": self.tick,
            "alerts": self.alerts,
            "flags": self.flags,
            "fouls": self.fouls,
            "cards": self.cards,
            "goals": self.goals,
            "teams": {
                team.ident: [team.goals, team.discipline, team.cards,
                             team.fouls, team.offsides, team.times]
                for team in self.teams.values()
            },
        }

    def restore(self, snap):
        """Rebuild team objects from a snapshot dict."""
        self.tick = snap["tick"]
        self.alerts = snap["alerts"]
        self.flags = snap["flags"]
        self.fouls = snap["fouls"]
        self.cards = snap["cards"]
        self.goals = snap["goals"]
        for ident, values in snap["teams"].items():
            team = self.teams.get(ident)
            if team is None:
                continue
            team.goals, team.discipline, team.cards = values[0], values[1], values[2]
            team.fouls, team.offsides, team.times = values[3], values[4], values[5]


def build_match(home, away, mode):
    """Construct a fully validated match or return None on bad identifiers."""
    if home == away or mode not in MODES:
        return None
    return Match(home=home, away=away, mode=mode,
                 teams={home: Team(home), away: Team(away)})


def penalty_for(kind, mode):
    """Integer basis-point penalty for a flag kind under a severity mode."""
    base = FLAG_KINDS.get(kind)
    if base is None:
        return None
    return base * MODE_WEIGHT[mode]
