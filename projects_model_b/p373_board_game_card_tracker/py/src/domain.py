"""Card entities, condition constants, and invariant-preserving builders."""
from __future__ import annotations

from dataclasses import dataclass

from lexer import LexError, decode_int, decode_token

CONDITIONS = ("MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED")
COND_WEIGHTS = {
    "MINT": 1000,
    "NEAR_MINT": 850,
    "EXCELLENT": 700,
    "GOOD": 450,
    "PLAYED": 200,
}
UPDATE_FIELDS = {"qty", "condition", "folder", "tag", "value"}


@dataclass
class Card:
    """One immutable collection record with an exact integer score."""

    card_id: str
    name: str
    qty: int
    condition: str
    folder: str
    tag: str
    value: int

    def score(self) -> int:
        """Return quantity-weighted condition score using floor division."""
        return self.qty * self.value * COND_WEIGHTS[self.condition] // 1000

    def line(self) -> str:
        """Render the canonical card token line used by search output."""
        return (
            f"CARD id={self.card_id} name={self.name} qty={self.qty} "
            f"cond={self.condition} folder={self.folder} tag={self.tag} "
            f"value={self.value} score={self.score()}"
        )


def normalize_condition(raw: str) -> str:
    """Validate and return an uppercase condition name."""
    condition = raw.upper()
    if condition not in COND_WEIGHTS:
        raise LexError("ARG")
    return condition


def build_card(args: list[str]) -> Card:
    """Build a card from the six required plus optional value arguments."""
    if len(args) not in (6, 7):
        raise LexError("SYNTAX")
    ident, name, qty_raw, cond_raw, folder, tag = args[:6]
    value_raw = args[6] if len(args) == 7 else "10"
    return Card(
        decode_token(ident),
        decode_token(name),
        decode_int(qty_raw, 1, 999),
        normalize_condition(cond_raw),
        decode_token(folder),
        decode_token(tag),
        decode_int(value_raw, 0, 9999),
    )


def apply_field(card: Card, field: str, raw: str) -> Card:
    """Return a changed copy after validating one update field."""
    if field not in UPDATE_FIELDS:
        raise LexError("UNKNOWN")
    if field == "qty":
        changed = decode_int(raw, 1, 999)
    elif field == "value":
        changed = decode_int(raw, 0, 9999)
    elif field == "condition":
        changed = normalize_condition(raw)
    else:
        changed = decode_token(raw)
    values = {
        "qty": card.qty,
        "condition": card.condition,
        "folder": card.folder,
        "tag": card.tag,
        "value": card.value,
    }
    values[field] = changed
    return Card(card.card_id, card.name, values["qty"], values["condition"],
                values["folder"], values["tag"], values["value"])
