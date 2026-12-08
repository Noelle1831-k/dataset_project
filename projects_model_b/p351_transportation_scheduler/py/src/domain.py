"""Trip entity, modes, invariants, and deterministic plan score."""
from dataclasses import dataclass, replace
from typing import Dict

from lexer import LexError, parse_int, parse_token

MODES = ("bus", "car", "rail", "walk")
MODE_PENALTY = {"bus": 0, "rail": 50, "car": 150, "walk": 400}
MUTABLE = ("mode", "duration_min", "cost_cents", "seats")


class DomainError(Exception):
    """Domain invariant failure carrying an ERR code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Trip:
    """One immutable scheduled transportation option."""

    id: str
    origin: str
    destination: str
    mode: str
    distance_m: int
    duration_min: int
    cost_cents: int
    seats: int


def _mode(value: str) -> str:
    if value not in MODES:
        raise DomainError("ERR BAD_ARG")
    return value


def build_trip(pairs: Dict[str, str]) -> Trip:
    """Build a validated trip from decoded register fields."""
    try:
        trip = Trip(
            parse_token(pairs["id"]),
            parse_token(pairs["origin"]),
            parse_token(pairs["destination"]),
            _mode(pairs["mode"]),
            parse_int(pairs["distance_m"], 0, 2000000),
            parse_int(pairs["duration_min"], 1, 10000),
            parse_int(pairs["cost_cents"], 0, 10000000),
            parse_int(pairs["seats"], 0, 1000),
        )
    except KeyError:
        raise DomainError("ERR BAD_ARG") from None
    except LexError as exc:
        raise DomainError(exc.code) from None
    return trip


def apply_changes(trip: Trip, pairs: Dict[str, str]) -> Trip:
    """Apply a non-empty subset of mutable update fields."""
    changes = [key for key in pairs if key in MUTABLE and key != "id"]
    if not changes or any(key != "id" and key not in MUTABLE for key in pairs):
        raise DomainError("ERR BAD_FIELD")
    values = {}
    if "mode" in pairs:
        values["mode"] = _mode(pairs["mode"])
    for key, low, high in (
        ("duration_min", 1, 10000),
        ("cost_cents", 0, 10000000),
        ("seats", 0, 1000),
    ):
        if key in pairs:
            try:
                values[key] = parse_int(pairs[key], low, high)
            except LexError as exc:
                raise DomainError(exc.code) from None
    return replace(trip, **values)


def score_of(trip: Trip) -> int:
    """Lower-is-better integer utility score."""
    return trip.duration_min * 100 + trip.cost_cents // 100 + MODE_PENALTY[trip.mode]
