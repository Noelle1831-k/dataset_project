"""Domain entities, status constants and scoring invariants."""

STATUS_PENDING = "pending"
STATUS_RECORDED = "recorded"
STATUS_ALL = "all"

METRIC_FIELDS = ("goals", "assists", "minutes")
FIELD_LIMITS = {"goals": 99, "assists": 99, "minutes": 999}
FIELD_WEIGHTS = {"goals": 400, "assists": 250, "minutes": 5}

VERDICT_ELITE = 20000
VERDICT_STRONG = 12000
VERDICT_SOLID = 6000


def build_match(match_id, sport, home, away):
    """Create a pending match record with absent metrics."""
    return {
        "id": match_id,
        "sport": sport,
        "home": home,
        "away": away,
        "status": STATUS_PENDING,
        "goals": None,
        "assists": None,
        "minutes": None,
    }


def copy_match(match):
    """Shallow defensive copy so journal snapshots stay immutable."""
    return dict(match)


def is_recorded(match):
    """True when all three performance metrics have been captured."""
    return match["status"] == STATUS_RECORDED


def performance_score(match):
    """Integer performance score; pending rows contribute zero."""
    if not is_recorded(match):
        return 0
    total = 0
    for field in METRIC_FIELDS:
        total += match[field] * FIELD_WEIGHTS[field]
    return total


def verdict_for(score, status):
    """Coarse performance band used by match reports."""
    if status != STATUS_RECORDED:
        return "PENDING"
    if score >= VERDICT_ELITE:
        return "ELITE"
    if score >= VERDICT_STRONG:
        return "STRONG"
    if score >= VERDICT_SOLID:
        return "SOLID"
    return "DEVELOPING"


def field_value(match, field):
    """Metric value, or -1 when the match is still pending."""
    if not is_recorded(match):
        return -1
    return match[field]


def apply_metric(match, field, value):
    """Write a validated metric and mark the match as recorded."""
    match[field] = value
    if all(match[name] is not None for name in METRIC_FIELDS):
        match["status"] = STATUS_RECORDED


def render_metric(match, field):
    """Metric cell for tabular output; pending rows render as a dash."""
    if not is_recorded(match):
        return "-"
    return str(match[field])


def render_score(match):
    """Score cell for tabular output; pending rows render as a dash."""
    if not is_recorded(match):
        return "-"
    return str(performance_score(match))
