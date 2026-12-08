"""Hero value objects, class limits, derived status and score invariants."""

CLASSES = ("knight", "rogue", "mage")
STATUSES = ("active", "wounded", "fallen")
ACTIONS = ("attack", "guard", "search", "rest")
SORTS = ("score", "gold", "hp")
LIMITS = {"hp": (1, 9999), "atk": (0, 999), "def": (0, 999),
          "gold": (0, 9999), "floor": (1, 99)}
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def valid_id(hero_id):
    """Check identifier length and the portable alphanumeric character set."""
    if not hero_id or len(hero_id) > 12:
        return False
    for char in hero_id:
        if char not in ID_CHARS:
            return False
    return True


def status_for(hp, max_hp):
    """Derive one of the three lifecycle statuses from integer health."""
    if hp <= 0:
        return "fallen"
    if hp * 3 <= max_hp:
        return "wounded"
    return "active"


def compute_score(hero):
    """Apply the canonical integer scoring formula."""
    return (hero["hp"] * 3 + hero["atk"] * 7 + hero["def"] * 4
            + hero["gold"] * 2 + hero["floor"] * 15
            + hero["kills"] * 20 + hero["turns"] * 5)


def make_hero(values):
    """Build a normalized hero record from already range-checked fields."""
    hero = {
        "id": values["hero"], "class": values["class"],
        "hp": values["hp"], "max_hp": values["hp"],
        "atk": values["atk"], "def": values["def"],
        "gold": values["gold"], "floor": values["floor"],
        "turns": 0, "kills": 0, "score": 0,
    }
    refresh(hero)
    return hero


def refresh(hero):
    """Recompute status and score after any mutation."""
    hero["hp"] = max(0, min(9999, hero["hp"]))
    hero["status"] = status_for(hero["hp"], hero["max_hp"])
    hero["score"] = compute_score(hero)
    return hero


def copy_hero(hero):
    """Return a detached dictionary suitable for journal snapshots and replay."""
    return dict(hero)
