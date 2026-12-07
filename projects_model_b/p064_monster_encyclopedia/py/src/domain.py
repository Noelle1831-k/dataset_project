"""Domain entities, constants, and invariant checks for monsters."""
from dataclasses import dataclass
from lexer import ELEMENTS, LexError, bounded, decode_int

FIELDS = ("name", "element", "hp", "atk", "def", "reward")
NUMERIC = {"hp": (1, 9999), "atk": (0, 999), "def": (0, 999), "reward": (0, 999)}


def tier_for(reward):
    """Derive the display tier from reward points."""
    if reward >= 50:
        return "boss"
    if reward >= 20:
        return "elite"
    return "normal"


def check_name(name):
    """Names must be compact printable tokens."""
    if not 1 <= len(name) <= 24 or any(ch in "=\t" for ch in name):
        raise LexError("bad name")
    return name


def check_element(element):
    """Restrict monsters to the six canonical elements."""
    if element not in ELEMENTS:
        raise LexError("bad element")
    return element


def field_value(field, raw):
    """Decode one mutable field, including all of its policy bounds."""
    if field == "name":
        return check_name(raw)
    if field == "element":
        return check_element(raw)
    if field not in NUMERIC:
        raise LexError("bad field")
    low, high = NUMERIC[field]
    return bounded(decode_int(raw), low, high)


@dataclass
class Monster:
    """A single immutable-by-convention encyclopedia entry."""
    id: int
    name: str
    element: str
    hp: int
    atk: int
    defense: int
    reward: int
    defeated: int = 0

    @property
    def tier(self):
        return tier_for(self.reward)

    def line(self):
        """Render the canonical one-line record."""
        return (f"MONSTER id={self.id} name={self.name} element={self.element} "
                f"hp={self.hp} atk={self.atk} def={self.defense} reward={self.reward} "
                f"tier={self.tier} defeated={self.defeated}")
