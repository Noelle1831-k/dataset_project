"""Board entities, bounded constants, and domain invariants."""

from dataclasses import dataclass

BOARD_MIN = 0
BOARD_MAX = 100
POWER_MIN = 1
POWER_MAX = 1000
SUPPLY_MIN = 0
SUPPLY_MAX = 1000
TARGET_MIN = 1
TARGET_MAX = 10000

ACTIVE = "ACTIVE"
ROUTED = "ROUTED"
FACTIONS = ("A", "B")
STATUSES = (ACTIVE, ROUTED)


@dataclass
class Unit:
    """A single board unit with deterministic mutable state."""

    uid: str
    faction: str
    x: int
    y: int
    power: int
    supply: int
    status: str = ACTIVE

    def clone(self):
        """Return an independent copy suitable for an undo snapshot."""
        return Unit(self.uid, self.faction, self.x, self.y, self.power,
                    self.supply, self.status)

    def can_act(self):
        """Report whether the unit may still move or engage."""
        return self.status == ACTIVE


def make_unit(uid, faction, x, y, power, supply):
    """Build and validate a fresh active unit."""
    if faction not in FACTIONS:
        raise ValueError("faction")
    if not (BOARD_MIN <= x <= BOARD_MAX and BOARD_MIN <= y <= BOARD_MAX):
        raise ValueError("board")
    if not (POWER_MIN <= power <= POWER_MAX):
        raise ValueError("power")
    if not (SUPPLY_MIN <= supply <= SUPPLY_MAX):
        raise ValueError("supply")
    return Unit(uid, faction, x, y, power, supply, ACTIVE)


def unit_line(unit):
    """Render the canonical one-line representation of a unit."""
    return (f"UNIT id={unit.uid} faction={unit.faction} x={unit.x} "
            f"y={unit.y} power={unit.power} supply={unit.supply} "
            f"status={unit.status}")


def status_for_power(power):
    """Map remaining power to the public unit status."""
    return ACTIVE if power > 0 else ROUTED


def clamp_board(value):
    """Keep a coordinate inside the board for advisory output."""
    return max(BOARD_MIN, min(BOARD_MAX, value))


def unit_payload(unit):
    """Convert a unit into a plain dictionary for snapshots."""
    return {
        "uid": unit.uid,
        "faction": unit.faction,
        "x": unit.x,
        "y": unit.y,
        "power": unit.power,
        "supply": unit.supply,
        "status": unit.status,
    }


def unit_from_payload(payload):
    """Rebuild a unit from a journal snapshot dictionary."""
    return Unit(
        payload["uid"], payload["faction"], payload["x"], payload["y"],
        payload["power"], payload["supply"], payload["status"],
    )
