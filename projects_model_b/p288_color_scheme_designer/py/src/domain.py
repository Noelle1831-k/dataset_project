"""Palette entities, role policy constants, and integer color math."""
from dataclasses import dataclass
from typing import Tuple

ROLES = ("primary", "accent", "neutral", "background", "text")
ROLE_BONUS = {"primary": 200, "accent": 150, "neutral": 100, "background": 50, "text": 0}


@dataclass(frozen=True)
class Color:
    """Immutable palette entry with precomputed luminance and harmony score."""
    ident: str
    hex_code: str
    role: str
    red: int
    green: int
    blue: int
    lum: int
    score: int


def channel_values(hex_code: str) -> Tuple[int, int, int]:
    """Split a canonical hex string into three byte channels."""
    return int(hex_code[1:3], 16), int(hex_code[3:5], 16), int(hex_code[5:7], 16)


def luminance(red: int, green: int, blue: int) -> int:
    """Compute a 0..10000 integer luminance from RGB bytes."""
    weighted = 2126 * red + 7152 * green + 722 * blue
    return weighted // 255


def harmony_score(lum: int, role: str) -> int:
    """Reward mid luminance and give a modest, explicit role bonus."""
    return 10000 - abs(lum - 5000) + ROLE_BONUS[role]


def build_color(ident: str, hex_code: str, role: str) -> Color:
    """Construct a validated color entity from canonical scalar values."""
    red, green, blue = channel_values(hex_code)
    lum = luminance(red, green, blue)
    return Color(ident, hex_code, role, red, green, blue, lum, harmony_score(lum, role))


def render_color(color: Color) -> str:
    """Render the stable row representation used by filters and checks."""
    return (
        f"ROW id={color.ident} hex={color.hex_code} role={color.role} "
        f"lum={color.lum} score={color.score}"
    )
