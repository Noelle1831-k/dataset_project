"""Device entities, protocol vocabularies, builders, and invariant guards."""
from __future__ import annotations

from dataclasses import dataclass
from lexer import CommandError

KINDS = ("camera", "sensor", "gateway", "hub", "thermostat")
STATUSES = ("active", "quarantined", "offline")
SORTS = ("id", "score", "risk")
ORDERS = ("asc", "desc")
ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_-"
MAX_SCORE = 1000
QUARANTINE_RISK = 60


@dataclass
class Device:
    """A registered IoT endpoint and its accumulated monitoring state."""

    id: str
    kind: str
    score: int
    status: str
    risk: int = 0
    scans: int = 0

    def snapshot(self) -> dict[str, object]:
        return {
            "id": self.id,
            "kind": self.kind,
            "score": self.score,
            "status": self.status,
            "risk": self.risk,
            "scans": self.scans,
        }

    @classmethod
    def restore(cls, snap: dict[str, object]) -> "Device":
        return cls(
            str(snap["id"]), str(snap["kind"]), int(snap["score"]),
            str(snap["status"]), int(snap["risk"]), int(snap["scans"]),
        )


def validate_id(token: str) -> str:
    """Enforce the compact ASCII identifier contract."""
    if not 1 <= len(token) <= 16 or any(ch not in ID_CHARS for ch in token):
        raise CommandError("BAD_ID")
    return token


def validate_kind(token: str) -> str:
    if token not in KINDS:
        raise CommandError("BAD_KIND")
    return token


def validate_status(token: str) -> str:
    if token not in STATUSES:
        raise CommandError("BAD_STATUS")
    return token


def validate_score(token: str) -> int:
    if not token or any(ch < "0" or ch > "9" for ch in token):
        raise CommandError("BAD_SCORE")
    if len(token) > 1 and token[0] == "0":
        raise CommandError("BAD_SCORE")
    value = int(token)
    if value > MAX_SCORE:
        raise CommandError("BAD_SCORE")
    return value


def build_device(identifier: str, kind: str, score: int) -> Device:
    """Create an active, unscanned device after all field checks pass."""
    return Device(identifier, kind, score, "active", 0, 0)
