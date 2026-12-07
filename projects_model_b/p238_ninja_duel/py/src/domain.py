"""Ninja entities, style ring, scoring rules and fixed engine limits."""
STYLES = ("blade", "shuriken", "chain")
MOVES = ("strike", "guard", "feint", "shuriken")
STATUS_READY = "ready"
STATUS_DUELING = "dueling"
STATUS_DEFEATED = "defeated"
STATUSES = (STATUS_READY, STATUS_DUELING, STATUS_DEFEATED)
MAX_NINJAS = 64
JOURNAL_LIMIT = 100
FATIGUE_TICK = 12


class Ninja:
    """Mutable duelist with exact integer combat statistics."""

    __slots__ = ("id", "max_hp", "hp", "atk", "dfn", "spd", "style", "status", "guard", "wins")

    def __init__(self, ident: str, hp: int, atk: int, dfn: int, spd: int, style: str) -> None:
        self.id = ident
        self.max_hp = hp
        self.hp = hp
        self.atk = atk
        self.dfn = dfn
        self.spd = spd
        self.style = style
        self.status = STATUS_READY
        self.guard = 0
        self.wins = 0

    def clone(self) -> "Ninja":
        copy = Ninja(self.id, self.max_hp, self.atk, self.dfn, self.spd, self.style)
        copy.hp = self.hp
        copy.status = self.status
        copy.guard = self.guard
        copy.wins = self.wins
        return copy

    def pct_hp(self) -> int:
        return self.hp * 100 // self.max_hp

    def score(self) -> int:
        return self.atk * 3 + self.dfn * 2 + self.spd * 2 + self.hp // 10 + self.wins * 50


def style_beats(attacker_style: str, defender_style: str) -> bool:
    """Return True when the attacker sits one step ahead of the style ring."""
    return (attacker_style == "blade" and defender_style == "chain") or \
           (attacker_style == "chain" and defender_style == "shuriken") or \
           (attacker_style == "shuriken" and defender_style == "blade")


def valid_ninja(ninja: Ninja) -> bool:
    return (1 <= ninja.hp <= 9999 and 1 <= ninja.atk <= 999 and
            0 <= ninja.dfn <= 999 and 0 <= ninja.spd <= 999 and ninja.style in STYLES)
