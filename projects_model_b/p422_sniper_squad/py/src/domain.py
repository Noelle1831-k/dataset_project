"""Immutable domain vocabulary plus sniper and mission constructors."""

READY = "READY"
ASSIGNED = "ASSIGNED"
OPEN = "OPEN"
CLEARED = "CLEARED"
FAILED = "FAILED"

LIGHT = "light"
HEAVY = "heavy"
WEAPONS = (LIGHT, HEAVY)


def sniper_cost(skill, stealth, weapon):
    weapon_part = 20 if weapon == HEAVY else 0
    return 30 + 2 * skill + stealth + weapon_part


def shot_power(skill, stealth, weapon):
    weapon_part = 18 if weapon == HEAVY else 10
    return 2 * skill + stealth + weapon_part


def mission_target(threat, difficulty):
    return threat + 8 * difficulty


def build_sniper(ident, skill, stealth, weapon):
    if weapon not in WEAPONS:
        raise ValueError("range")
    if not (0 <= skill <= 100 and 0 <= stealth <= 100):
        raise ValueError("range")
    return {
        "id": ident,
        "skill": skill,
        "stealth": stealth,
        "weapon": weapon,
        "status": READY,
        "cleared": 0,
    }


def build_mission(ident, threat, difficulty, reward):
    if not (10 <= threat <= 240 and 1 <= difficulty <= 5 and 0 <= reward <= 1000):
        raise ValueError("range")
    return {
        "id": ident,
        "threat": threat,
        "difficulty": difficulty,
        "reward": reward,
        "status": OPEN,
        "sniper": None,
    }


def power_of(sniper):
    return shot_power(sniper["skill"], sniper["stealth"], sniper["weapon"])


def target_of(mission):
    return mission_target(mission["threat"], mission["difficulty"])
