"""Domain entities, terrain tables, and pure combat rules."""

from dataclasses import dataclass

MAX_REALMS = 8
MAX_ARMIES_PER_REALM = 8
MAX_RECRUIT = 20000

ACTIVE = "active"
CONQUERED = "conquered"
HOME = "home"
DESTROYED = "destroyed"

ATTACK_TABLE = {
    "plain": {"plain": 10, "forest": -5, "hills": 0, "marsh": -10},
    "forest": {"plain": -10, "forest": 10, "hills": 5, "marsh": 0},
    "hills": {"plain": 0, "forest": 5, "hills": 10, "marsh": -5},
    "marsh": {"plain": -5, "forest": 0, "hills": -5, "marsh": 10},
}
DEFENCE_BONUS = {"plain": 0, "forest": 15, "hills": 25, "marsh": 5}


@dataclass
class Realm:
    name: str
    gold: int
    food: int
    garrison: int
    terrain: str
    conquered: int = 0
    status: str = ACTIVE


@dataclass
class Army:
    ident: str
    realm: str
    troops: int
    terrain: str
    status: str = HOME


@dataclass
class Battle:
    victory: bool
    attack: int
    defence: int
    losses: int
    survivors: int
    loot_gold: int
    loot_food: int
    defender_losses: int = 0


def build_realm(name, gold, food, garrison, terrain):
    """Build a realm with the canonical active status."""
    return Realm(name, gold, food, garrison, terrain, 0, ACTIVE)


def build_army(ident, realm, troops, terrain):
    """Build a newly recruited home army."""
    return Army(ident, realm, troops, terrain, HOME)


def attack_power(troops, training, defender_terrain):
    """Compute scaled attack strength with terrain training modifiers."""
    bonus = ATTACK_TABLE[training][defender_terrain]
    return troops * (100 + bonus) // 100


def defence_power(garrison, terrain):
    """Compute scaled garrison strength from the defender's terrain."""
    return garrison * (100 + DEFENCE_BONUS[terrain]) // 100


def resolve_battle(army, defender):
    """Resolve combat and return all casualty and loot quantities."""
    attack = attack_power(army.troops, army.terrain, defender.terrain)
    defence = defence_power(defender.garrison, defender.terrain)
    if attack > defence:
        losses = min(army.troops, defender.garrison // 3 + 1)
        survivors = army.troops - losses
        return Battle(True, attack, defence, losses, survivors,
                      defender.gold // 4, defender.food // 4)
    losses = min(army.troops, max(1, army.troops // 4))
    survivors = army.troops - losses
    defence_losses = min(defender.garrison, attack * 3 // 1000 + 1)
    return Battle(False, attack, defence, losses, survivors, 0, 0,
                  defence_losses)


def realm_score(realm, living_troops):
    """Compute the deterministic integer leaderboard score."""
    return (realm.conquered * 1000 + realm.garrison * 2
            + realm.gold // 10 + realm.food // 20 + living_troops)
