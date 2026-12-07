"use strict";

const { AppError, MODE_PLANNED, buildTrip, cloneTrip } = require("./domain");

function createEngine(registry, journal) {
  function register(tripId, dest, days, budget, mode) {
    if (registry.has(tripId)) {
      throw new AppError("DUP");
    }
    const trip = buildTrip(tripId, dest, days, budget, mode);
    journal.record(tripId, null);
    registry.add(trip);
    return trip;
  }

  function update(tripId, days, budget) {
    const trip = registry.get(tripId);
    if (trip === null) {
      throw new AppError("NOTFOUND");
    }
    if (trip.mode !== MODE_PLANNED) {
      throw new AppError("POLICY");
    }
    const revised = buildTrip(tripId, trip.dest, days, budget, trip.mode);
    journal.record(tripId, cloneTrip(trip));
    registry.put(revised);
    return revised;
  }

  function remove(tripId) {
    const trip = registry.get(tripId);
    if (trip === null) {
      throw new AppError("NOTFOUND");
    }
    if (trip.mode !== MODE_PLANNED) {
      throw new AppError("POLICY");
    }
    journal.record(tripId, cloneTrip(trip));
    registry.remove(tripId);
    return trip;
  }

  function rollback(count) {
    return journal.rollback(count, registry);
  }

  return { register, update, remove, rollback };
}

module.exports = { createEngine };
