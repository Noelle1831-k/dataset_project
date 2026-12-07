"""Sports-team entities, invariants, and exact aggregate arithmetic."""

from dataclasses import dataclass, field

GOALS_MAX = 99
ASSISTS_MAX = 99
SHOTS_MAX = 999
POSSESSION_MAX = 100
SCORE_CAP = 10000


@dataclass
class Game:
    """One immutable-identity performance record."""

    gid: int
    goals: int
    assists: int
    shots: int
    possession: int


@dataclass
class Team:
    """A registered team and its append-only game sequence."""

    team_id: str
    name: str
    next_gid: int = 1
    games: list = field(default_factory=list)

    def find_game(self, gid):
        """Return the game with the requested ID, or None."""
        for game in self.games:
            if game.gid == gid:
                return game
        return None


def new_team(team_id, name):
    """Build an empty team."""
    return Team(team_id=team_id, name=name)


def new_game(gid, goals, assists, shots, possession):
    """Build a game and enforce its field invariant."""
    if goals > shots:
        raise ValueError("CONFLICT")
    return Game(gid, goals, assists, shots, possession)


def accuracy_bp(goals, shots):
    """Return shooting accuracy in basis points, capped at 10000."""
    if shots <= 0:
        return 0
    return min(10000, 10000 * goals // shots)


def score_values(goals, assists, shots, possession):
    """Score one game's raw values on the shared 0..10000 scale."""
    total = possession * 55 + accuracy_bp(goals, shots) * 2 // 5
    total += goals * 300 + assists * 200 + shots // 5
    return min(SCORE_CAP, total)


def score_totals(games, totals):
    """Score an aggregate without constructing floating-point means."""
    count = len(games)
    if count == 0:
        return 0
    goals, assists, shots, possession = totals
    goals_avg = 100 * goals // count
    assists_avg = 100 * assists // count
    shots_avg = 100 * shots // count
    possession_avg = possession // count
    total = possession_avg * 55 + accuracy_bp(goals, shots) * 2 // 5
    total += goals_avg * 3 + assists_avg * 2 + shots_avg // 5
    return min(SCORE_CAP, total)


def grade_for(score):
    """Map a score to a deterministic performance band."""
    if score >= 7000:
        return "ELITE"
    if score >= 5000:
        return "STRONG"
    if score >= 3000:
        return "SOLID"
    if score >= 1500:
        return "DEVELOPING"
    return "WEAK"


def totals_for(games):
    """Sum the four recorded integer fields."""
    goals = 0
    assists = 0
    shots = 0
    possession = 0
    for game in games:
        goals += game.goals
        assists += game.assists
        shots += game.shots
        possession += game.possession
    return goals, assists, shots, possession


def insight_for(games, accuracy, possession_avg, goals_avg):
    """Choose the first applicable coaching insight."""
    if len(games) == 0 or sum(game.shots for game in games) == 0:
        return "NO_SHOTS"
    if accuracy < 3500 and 100 * sum(game.shots for game in games) // len(games) >= 500:
        return "FINISHING"
    if possession_avg < 50:
        return "POSSESSION"
    if goals_avg < 100:
        return "ATTACK"
    return "BALANCED"


def trend_for(games):
    """Compare the latest game score with earlier-game mean."""
    if len(games) <= 1:
        return "FLAT"
    earlier = 0
    for game in games[:-1]:
        earlier += score_values(game.goals, game.assists, game.shots, game.possession)
    previous_mean = earlier // (len(games) - 1)
    latest = score_values(games[-1].goals, games[-1].assists, games[-1].shots,
                          games[-1].possession)
    if latest > previous_mean:
        return "UP"
    if latest < previous_mean:
        return "DOWN"
    return "FLAT"
