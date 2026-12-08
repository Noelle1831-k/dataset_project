"""Stateful maintenance operations and threshold policy."""

from domain import (
    COST_MAX,
    INTERVAL_MAX,
    INTERVAL_MIN,
    MAX_RECORDS,
    MILEAGE_MAX,
    YEAR_MAX,
    YEAR_MIN,
    DomainError,
    build_record,
    build_vehicle,
    due_status,
    normalize_type,
)
from lexer import decode_int, decode_text, require_keys


class OperationEngine:
    """Apply validated mutations to a repository and its journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        """Register one vehicle and return the canonical acknowledgement."""
        vehicle_id, make, year, mileage, interval = require_keys(
            args, ("id", "make", "year", "mileage", "interval")
        )
        vehicle_id = decode_text(vehicle_id, 1, 16)
        make = decode_text(make, 1, 20)
        year = decode_int(year, YEAR_MIN, YEAR_MAX)
        mileage = decode_int(mileage, 0, MILEAGE_MAX)
        interval = decode_int(interval, INTERVAL_MIN, INTERVAL_MAX)
        vehicle = build_vehicle(vehicle_id, make, year, mileage, interval)
        self.repository.add(vehicle)
        self.journal.record_register(vehicle_id)
        return (
            f"OK REGISTER id={vehicle_id} year={year} due={vehicle.due}"
        )

    def service(self, args):
        """Append a service event and advance the odometer/due point."""
        vehicle_id, kind, km, cost = require_keys(
            args, ("id", "type", "km", "cost")
        )
        vehicle_id = decode_text(vehicle_id, 1, 16)
        kind = normalize_type(kind)
        km = decode_int(km, 0, MILEAGE_MAX)
        cost = decode_int(cost, 0, COST_MAX)
        vehicle = self.repository.get(vehicle_id)
        if vehicle is None:
            raise DomainError("NOT_FOUND")
        if vehicle.services >= MAX_RECORDS:
            raise DomainError("CAPACITY")
        record = build_record(vehicle, vehicle.services + 1, kind, km, cost)
        self.journal.record_service(vehicle.clone())
        vehicle.records.append(record)
        vehicle.services += 1
        vehicle.mileage = km
        vehicle.cost += cost
        vehicle.last_type = kind
        vehicle.due += vehicle.interval
        return (
            f"OK SERVICE id={vehicle_id} type={kind} km={km} cost={cost} "
            f"count={vehicle.services} due={vehicle.due}"
        )

    def due_snapshot(self, vehicle):
        """Return the remaining distance and alert status for a vehicle."""
        remaining = vehicle.due - vehicle.mileage
        return remaining, due_status(remaining, vehicle.interval)
