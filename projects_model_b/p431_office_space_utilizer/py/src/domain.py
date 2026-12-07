"""Workspace entities, limits, and invariant checks."""
from dataclasses import dataclass

MIN_SEATS = 1
MAX_SEATS = 1000
MAX_OCCUPIED = 1000
BASIS_POINTS = 10000
OVER_UTIL = 9000
UNDER_UTIL = 4000


class DomainError(ValueError):
    """A domain invariant failure with a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Workspace:
    """An immutable desk/zone occupancy record."""

    wid: str
    zone: str
    seats: int
    occupied: int

    def utilization_bps(self):
        """Return floored occupancy in basis points."""
        return self.occupied * BASIS_POINTS // self.seats


def build_workspace(wid, zone, seats, occupied):
    """Construct a record after validating all invariants."""
    if seats < MIN_SEATS or seats > MAX_SEATS:
        raise DomainError("BAD_INT")
    if occupied < 0 or occupied > seats or occupied > MAX_OCCUPIED:
        raise DomainError("BAD_INT")
    return Workspace(wid, zone, seats, occupied)


def checked_seats(value):
    """Validate a seat count independently of occupancy."""
    if value < MIN_SEATS or value > MAX_SEATS:
        raise DomainError("BAD_INT")
    return value


def checked_occupied(value, seats):
    """Validate occupancy against its seat capacity."""
    if value < 0 or value > seats or value > MAX_OCCUPIED:
        raise DomainError("BAD_INT")
    return value


def render_workspace(ws):
    """Render a record in canonical protocol form."""
    return (
        f"WS id={ws.wid} zone={ws.zone} seats={ws.seats} "
        f"occupied={ws.occupied} utilization_bps={ws.utilization_bps()}"
    )
