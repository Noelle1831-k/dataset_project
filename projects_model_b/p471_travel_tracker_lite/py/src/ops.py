"""Stateful trip operations with policy checks and journal integration."""
import domain
from domain import AppError, MODE_PLANNED


class OperationEngine:
    """Applies validated mutations to a registry and records before-images."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, trip_id, dest, days, budget, mode):
        if self.registry.has(trip_id):
            raise AppError("DUP")
        trip = domain.build_trip(trip_id, dest, days, budget, mode)
        self.journal.record(trip_id, None)
        self.registry.add(trip)
        return trip

    def update(self, trip_id, days, budget):
        trip = self.registry.get(trip_id)
        if trip is None:
            raise AppError("NOTFOUND")
        if trip.mode != MODE_PLANNED:
            raise AppError("POLICY")
        revised = domain.build_trip(trip_id, trip.dest, days, budget, trip.mode)
        self.journal.record(trip_id, trip.copy())
        self.registry.put(revised)
        return revised

    def remove(self, trip_id):
        trip = self.registry.get(trip_id)
        if trip is None:
            raise AppError("NOTFOUND")
        if trip.mode != MODE_PLANNED:
            raise AppError("POLICY")
        self.journal.record(trip_id, trip.copy())
        self.registry.remove(trip_id)
        return trip

    def rollback(self, count):
        try:
            return self.journal.rollback(count, self.registry)
        except ValueError as issue:
            raise AppError(str(issue))
