"""Domain constants, player invariants and integer scoring rules."""

ROLES = ("GUARD", "WING", "POST")
ROLE_ANY = "ANY"
SORT_KEYS = ("score", "skill", "age", "fee", "name")
ORDERS = ("asc", "desc")
MIN_AGE, MAX_AGE = 16, 40
MIN_RATING, MAX_RATING = 1, 99
MAX_FEE = 1000000
MAX_BUDGET = 100000000
MAX_SLOTS = 50
MAX_JOURNAL_STEPS = 1000


def normalise_role(text):
    """Canonicalise a role token, returning None for an unsupported role."""
    role = text.upper()
    return role if role in ROLES else None


def age_factor(age):
    """Map an age bracket to a deterministic 0..100 multiplier."""
    if age <= 20:
        return 100
    if age <= 24:
        return 80
    if age <= 28:
        return 60
    if age <= 32:
        return 40
    return 20


def overall_score(player):
    """Weighted integer score: 60% skill, 30% potential, 10% age factor."""
    return (player["skill"] * 6 + player["potential"] * 3 + age_factor(player["age"])) // 10


def create_player(player_id, name, role, age, skill, potential, fee):
    """Build a validated player record with its derived score."""
    player = {
        "id": player_id,
        "name": name,
        "role": role,
        "age": age,
        "skill": skill,
        "potential": potential,
        "fee": fee,
        "score": 0,
    }
    player["score"] = overall_score(player)
    return player


def clone_player(player):
    """Copy a player so journal snapshots cannot alias live registry state."""
    return dict(player)


def role_ok(role):
    """Return whether a stored role is a supported domain value."""
    return role in ROLES


def rating_ok(value):
    """Check a skill or potential rating bound."""
    return MIN_RATING <= value <= MAX_RATING
