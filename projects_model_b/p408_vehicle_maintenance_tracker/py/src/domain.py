"""Vehicle and service entities plus domain invariants."""

from dataclasses import dataclass, field

SERVICE_TYPES = ("oil", "tire", "brake", "inspection")
YEAR_MIN = 1980
YEAR_MAX = 2100
MILEAGE_MAX = 10_000_000
INTERVAL_MIN = 1_000
INTERVAL_MAX = 100_000
COST_MAX = 1_000_000
MAX_VEHICLES = 64
MAX_RECORDS = 64


class DomainError(Exception):
    """Domain rule violation with a protocol-level code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class ServiceRecord:
    seq: int
    kind: str
    km: int
    cost: int

    def clone(self):
        return ServiceRecord(self.seq, self.kind, self.km, self.cost)


@dataclass
class Vehicle:
    id: str
    make: str
    year: int
    mileage: int
    interval: int
    due: int
    services: int = 0
    cost: int = 0
    last_type: str = "-"
    records: list = field(default_factory=list)

    def clone(self):
        return Vehicle(
            self.id,
            self.make,
            self.year,
            self.mileage,
            self.interval,
            self.due,
            self.services,
            self.cost,
            self.last_type,
            [record.clone() for record in self.records],
        )


def normalize_type(raw):
    """Validate and return one of the supported service categories."""
    if raw not in SERVICE_TYPES:
        raise DomainError("VALUE")
    return raw


def build_vehicle(vehicle_id, make, year, mileage, interval):
    """Create a registered vehicle with an initial maintenance due point."""
    if not 0 <= mileage <= MILEAGE_MAX:
        raise DomainError("RANGE")
    if not INTERVAL_MIN <= interval <= INTERVAL_MAX:
        raise DomainError("RANGE")
    if not YEAR_MIN <= year <= YEAR_MAX:
        raise DomainError("RANGE")
    return Vehicle(vehicle_id, make, year, mileage, interval, mileage + interval)


def build_record(vehicle, seq, kind, km, cost):
    """Create a service record after checking odometer and cost invariants."""
    if km < vehicle.mileage or km > MILEAGE_MAX:
        raise DomainError("RANGE")
    if cost < 0 or cost > COST_MAX:
        raise DomainError("RANGE")
    return ServiceRecord(seq, kind, km, cost)


def due_status(remaining, interval):
    """Classify a due point with exact integer threshold semantics."""
    if remaining <= 0:
        return "OVERDUE"
    if remaining <= interval // 4:
        return "SOON"
    return "OK"
