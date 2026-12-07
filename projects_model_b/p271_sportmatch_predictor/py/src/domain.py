"""Match entities, lifecycle status constants and the deterministic prediction model."""
BASIS = 10000
DRAW_WEIGHT = 1200
FORM_MAX = 1000
ADVANTAGE_MAX = 500
STATUS_PENDING = "PENDING"
STATUS_PREDICTED = "PREDICTED"
STATUS_RESOLVED = "RESOLVED"
PICK_ORDER = ("HOME", "DRAW", "AWAY")


class Match:
    """One fixture carrying statistical inputs, prediction output and result record."""
    __slots__ = ("mid", "sport", "home", "away", "form_home", "form_away",
                 "advantage", "h2h", "status", "p_home", "p_draw", "p_away",
                 "pick", "conf", "goals_home", "goals_away", "outcome", "score", "hit")

    def __init__(self, mid, sport, home, away):
        self.mid = mid
        self.sport = sport
        self.home = home
        self.away = away
        self.form_home = 0
        self.form_away = 0
        self.advantage = 0
        self.h2h = 0
        self.status = STATUS_PENDING
        self.p_home = 0
        self.p_draw = 0
        self.p_away = 0
        self.pick = ""
        self.conf = 0
        self.goals_home = 0
        self.goals_away = 0
        self.outcome = ""
        self.score = 0
        self.hit = 0


def build_match(mid, sport, home, away):
    """Entity builder used by the registry when a REGISTER command arrives."""
    return Match(mid, sport, home, away)


def compute_probabilities(match):
    """Derive (home, draw, away, pick, confidence) purely from integer inputs."""
    s_home = match.form_home * 2 + match.advantage + match.h2h
    s_away = match.form_away * 2 + (FORM_MAX - match.h2h)
    total = s_home + s_away + DRAW_WEIGHT
    p_home = s_home * BASIS // total
    p_away = s_away * BASIS // total
    p_draw = BASIS - p_home - p_away
    values = {"HOME": p_home, "DRAW": p_draw, "AWAY": p_away}
    pick = PICK_ORDER[0]
    conf = values[pick]
    for name in PICK_ORDER[1:]:
        if values[name] > conf:
            pick = name
            conf = values[name]
    return p_home, p_draw, p_away, pick, conf


def apply_prediction(match):
    """Run the model and stamp the entity as PREDICTED."""
    match.p_home, match.p_draw, match.p_away, match.pick, match.conf = compute_probabilities(match)
    match.status = STATUS_PREDICTED
    return match


def outcome_of(home_goals, away_goals):
    """Turn a final score into HOME / DRAW / AWAY."""
    if home_goals > away_goals:
        return "HOME"
    if home_goals < away_goals:
        return "AWAY"
    return "DRAW"


def score_against(match, outcome):
    """Integer accuracy score in 0..10000 plus the 0/1 hit flag."""
    actual = {"HOME": 0, "DRAW": 0, "AWAY": 0}
    actual[outcome] = BASIS
    distance = (abs(match.p_home - actual["HOME"]) + abs(match.p_draw - actual["DRAW"])
                + abs(match.p_away - actual["AWAY"]))
    score = BASIS - distance // 2
    hit = 1 if match.pick == outcome else 0
    return score, hit


def clone(match):
    """Deep-copy a match; snapshots must not alias live registry entities."""
    copy = build_match(match.mid, match.sport, match.home, match.away)
    for slot in Match.__slots__:
        setattr(copy, slot, getattr(match, slot))
    return copy


def is_consistent(match):
    """Invariant check: ranges hold and a predicted triple sums to 10000."""
    if match.form_home < 0 or match.form_home > FORM_MAX:
        return False
    if match.form_away < 0 or match.form_away > FORM_MAX:
        return False
    if match.advantage < 0 or match.advantage > ADVANTAGE_MAX:
        return False
    if match.h2h < 0 or match.h2h > FORM_MAX:
        return False
    if match.status == STATUS_PENDING:
        return True
    return match.p_home + match.p_draw + match.p_away == BASIS
