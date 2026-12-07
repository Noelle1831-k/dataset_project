"""Domain constants, entity builders and invariant helpers."""

from typing import Dict, List, Tuple

WEAPON_FACTORS = {"mk1": 10, "mk2": 13, "mk3": 16}
STATE_ALIVE = "alive"
STATE_DESTROYED = "destroyed"
STATUS_OK = 0
HULL_CAP = 200
SHIELD_CAP = 300
ENERGY_CAP = 300


def valid_identifier(text: str) -> bool:
    """Accept a 1..12 character identifier beginning with a letter."""
    if not 1 <= len(text) <= 12 or not text[0].isalpha():
        return False
    return all(ch.isalnum() or ch == "_" for ch in text)


def build_world(callsign: str, weapon: str, hull: int,
                shield: int, energy: int, credits: int) -> Dict[str, object]:
    """Construct a fresh run state."""
    return {
        "callsign": callsign,
        "weapon": weapon,
        "hull": hull,
        "shield": shield,
        "energy": energy,
        "credits": credits,
        "tick": 0,
        "score": 0,
        "gameover": False,
    }


def build_enemy(identifier: str, hull: int, threat: int, bounty: int) -> Dict[str, object]:
    """Build a normalized enemy record."""
    return {
        "id": identifier,
        "hull": hull,
        "max_hull": hull,
        "threat": threat,
        "bounty": bounty,
    }


def enemy_state(enemy: Dict[str, object]) -> str:
    """Return alive or destroyed for an enemy record."""
    return STATE_ALIVE if int(enemy["hull"]) > 0 else STATE_DESTROYED


def absorb_damage(shield: int, hull: int, damage: int) -> Tuple[int, int]:
    """Apply shield-first damage and clamp both survivability pools."""
    if damage <= shield:
        return shield - damage, hull
    overflow = damage - shield
    return 0, max(0, hull - overflow)


def clone_enemies(enemies: List[Dict[str, object]]) -> List[Dict[str, object]]:
    """Copy enemy records so journal snapshots cannot alias live state."""
    return [dict(enemy) for enemy in enemies]
