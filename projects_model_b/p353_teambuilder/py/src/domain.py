"""TeamBuilder entities, constants, invariants and scoring rules."""
ROLES = ("guard", "wing", "post")
DRILLS = ("offense", "defense", "condition")
SORTS = ("skill", "stamina", "salary", "id")
METRICS = ("rating", "wins", "budget", "roster")
TRAIN_COST = 10
MAX_STAT = 100


class DomainError(Exception):
    """A semantic failure that maps to an ERR line."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def make_team(team_id, name, budget):
    """Build the canonical team record."""
    return {"id": team_id, "name": name, "budget": budget,
            "wins": 0, "losses": 0, "roster": []}


def make_athlete(athlete_id, team_id, role, skill, stamina, salary):
    """Build the canonical athlete record."""
    return {"id": athlete_id, "team": team_id, "role": role,
            "skill": skill, "stamina": stamina, "salary": salary}


def athlete_score(athlete):
    """Deterministic player contribution used by lineup selection."""
    return athlete["skill"] * 3 + athlete["stamina"]


def team_power(team, roster):
    """Sum the best three player scores and the active roster bonus."""
    ordered = sorted(roster, key=lambda player: (-athlete_score(player), player["id"]))
    return sum(athlete_score(player) for player in ordered[:3]) + len(roster) * 5


def total_stamina(roster):
    """Tie-break aggregate for a club."""
    return sum(player["stamina"] for player in roster)


def total_skill(roster):
    """Secondary tie-break aggregate for a club."""
    return sum(player["skill"] for player in roster)


def team_rating(roster):
    """Leaderboard rating based on all signed players."""
    return sum(player["skill"] * 2 + player["stamina"] for player in roster)


def apply_drill(athlete, drill):
    """Apply exact capped training changes and return the new stats."""
    skill = athlete["skill"]
    stamina = athlete["stamina"]
    if drill == "offense":
        skill += 3
        stamina -= 1
    elif drill == "defense":
        skill += 1
        stamina += 2
    else:
        skill -= 1
        stamina += 4
    skill = min(MAX_STAT, max(0, skill))
    stamina = min(MAX_STAT, max(0, stamina))
    return skill, stamina


def median(values):
    """Lower-middle exact integer median for an already sorted sequence."""
    size = len(values)
    if size == 0:
        return 0
    if size % 2:
        return values[size // 2]
    return (values[size // 2 - 1] + values[size // 2]) // 2
