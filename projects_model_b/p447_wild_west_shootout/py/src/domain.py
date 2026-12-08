"""Domain entities, enumerations, builders, and numeric policy constants."""

from dataclasses import dataclass

ROLES = ("cowboy", "outlaw", "deputy", "townsfolk")
WEAPONS = ("revolver", "shotgun", "rifle")
DISTANCES = ("near", "mid", "far")
STATUS_UP = "up"
STATUS_DOWN = "down"
HP_MAX = 200
AMMO_MAX = 50
ACC_MAX = 10000
BOUNTY_MAX = 1000000
DEFENSE = {"cowboy": 2, "outlaw": 1, "deputy": 4, "townsfolk": 0}


class DomainError(Exception):
    """Raised when a value is syntactically valid but domain-invalid."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Combatant:
    ident: str
    name: str
    role: str
    hp: int
    ammo: int
    acc: int
    bounty: int
    weapon: str = "revolver"
    kills: int = 0
    status: str = STATUS_UP

    def score(self):
        """Compute a stable integer score from combat statistics."""
        return (self.bounty // 10 + self.kills * 100 + self.hp * 2
                + self.ammo * 3 + self.acc // 100)

    def clone(self):
        """Return a detached copy suitable for a journal snapshot."""
        return Combatant(self.ident, self.name, self.role, self.hp, self.ammo,
                         self.acc, self.bounty, self.weapon, self.kills,
                         self.status)


def read_text(args, key, code="ARG"):
    """Read a non-empty token while preserving its spelling."""
    value = args.get(key, "")
    if not value:
        raise DomainError(code)
    return value


def read_int(args, key, low, high, default=None):
    """Read a bounded integer, optionally applying an explicit default."""
    if key not in args:
        if default is None:
            raise DomainError("ARG")
        return default
    text = args[key]
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit():
        raise DomainError("ARG")
    value = int(text)
    if value < low or value > high:
        raise DomainError("RANGE")
    return value


def valid_ident(value):
    """Accept compact lowercase-safe identifiers and normalize them."""
    if not 1 <= len(value) <= 16:
        return None
    if not value[0].isalpha():
        return None
    if not all(char.isalnum() or char in "_-" for char in value):
        return None
    return value.lower()


def build_combatant(args):
    """Build a fresh combatant from normalized REGISTER arguments."""
    ident = valid_ident(read_text(args, "id"))
    if ident is None:
        raise DomainError("ARG")
    name = read_text(args, "name")
    if len(name) > 24 or not all(ch.isalnum() or ch in "_-" for ch in name):
        raise DomainError("ARG")
    role = read_text(args, "role").lower()
    if role not in ROLES:
        raise DomainError("ROLE")
    weapon = args.get("weapon", "revolver").lower()
    if weapon not in WEAPONS:
        raise DomainError("WEAPON")
    hp = read_int(args, "hp", 1, HP_MAX)
    ammo = read_int(args, "ammo", 0, AMMO_MAX)
    acc = read_int(args, "acc", 0, ACC_MAX)
    bounty = read_int(args, "bounty", 0, BOUNTY_MAX)
    return Combatant(ident, name, role, hp, ammo, acc, bounty, weapon)


def validate_role(role):
    """Normalize and validate a role token."""
    value = role.lower()
    if value not in ROLES:
        raise DomainError("ROLE")
    return value


def validate_weapon(weapon):
    """Normalize and validate a weapon token."""
    value = weapon.lower()
    if value not in WEAPONS:
        raise DomainError("WEAPON")
    return value
