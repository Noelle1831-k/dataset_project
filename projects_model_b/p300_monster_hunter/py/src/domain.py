"""Domain constants, monster catalog and hunter invariants."""

WEAPONS = {"bone": 1, "iron": 2, "steel": 3, "crystal": 4, "dragon": 5}
ARMORS = {"leather": 1, "chain": 2, "plate": 3, "rune": 4, "mythic": 5}
TACTICS = {"strike": 8, "trap": 14, "ambush": 20}
ZONES = ("forest", "desert", "volcano")
RANK_MAX = 5
TIER_MAX = 5
INITIAL_COINS = 300
CRAFT_UNIT_COST = 150

_MONSTERS = (
    {"id": "M001", "zone": "forest", "threat": 40, "reward": 180},
    {"id": "M002", "zone": "forest", "threat": 75, "reward": 340},
    {"id": "M003", "zone": "desert", "threat": 110, "reward": 520},
    {"id": "M004", "zone": "desert", "threat": 160, "reward": 760},
    {"id": "M005", "zone": "volcano", "threat": 210, "reward": 1050},
    {"id": "M006", "zone": "volcano", "threat": 270, "reward": 1400},
)


def monster_catalog():
    """Return independent monster records in canonical id order."""
    return [dict(monster) for monster in _MONSTERS]


def create_hunter(hunter_id, weapon, armor, rank):
    """Build a fully initialized hunter state."""
    return {
        "id": hunter_id,
        "weapon": weapon,
        "armor": armor,
        "rank": rank,
        "hunts": 0,
        "score": 0,
        "coins": INITIAL_COINS,
    }


def attack_power(hunter, tactic):
    """Integer attack formula used by every language port."""
    return (
        25
        + WEAPONS[hunter["weapon"]] * 14
        + ARMORS[hunter["armor"]] * 7
        + hunter["rank"] * 10
        + TACTICS[tactic]
    )


def hunt_rewards(hunter, monster, tactic):
    """Return (won, score_gain, coin_gain) for a deterministic encounter."""
    attack = attack_power(hunter, tactic)
    if attack >= monster["threat"]:
        return True, monster["reward"], monster["reward"] // 2
    return False, monster["threat"] // 10, monster["threat"] // 20


def tier_name(table, tier):
    """Resolve a tier number back to its canonical token."""
    for name, value in table.items():
        if value == tier:
            return name
    return "unknown"


def rank_after_hunt(current_rank, hunts):
    """Rank rises on every third completed hunt, capped at five."""
    if hunts % 3 == 0:
        return min(RANK_MAX, current_rank + 1)
    return current_rank
