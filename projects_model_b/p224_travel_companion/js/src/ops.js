"use strict";

const { buildTrip, cloneTrip, computeScore, isOpen, statusTransition, checkRanges } =
  require("./domain");
const { ADD, DEL, PATCH } = require("./journal");

function createEngine(registry, journal) {
  function register(tripId, name, route, dist, mins, budget) {
    if (registry.has(tripId)) {
      return { trip: null, err: "DUP_ID" };
    }
    const trip = buildTrip(tripId, name, route, dist, mins, budget, "ACTIVE");
    registry.add(trip);
    journal.recordAdd(trip);
    return { trip, err: null };
  }

  function readField(patch, key, fallback) {
    return Object.prototype.hasOwnProperty.call(patch, key) ? patch[key] : fallback;
  }

  function update(tripId, patch) {
    const current = registry.get(tripId);
    if (current === null) {
      return { trip: null, err: "NOT_FOUND" };
    }
    if (!isOpen(current)) {
      return { trip: null, err: "CLOSED" };
    }
    if (Object.keys(patch).length === 0) {
      return { trip: null, err: "NO_FIELDS" };
    }
    const before = cloneTrip(current);
    const dist = readField(patch, "dist", current.dist);
    const mins = readField(patch, "mins", current.mins);
    const budget = readField(patch, "budget", current.budget);
    const route = readField(patch, "route", current.route);
    const status = statusTransition(current.status, readField(patch, "status", current.status));
    checkRanges(dist, mins, budget);
    const after = buildTrip(tripId, current.name, route, dist, mins, budget, status);
    registry.replace(after);
    journal.recordPatch(before, after);
    return { trip: after, err: null };
  }

  function remove(tripId) {
    const current = registry.get(tripId);
    if (current === null) {
      return { trip: null, err: "NOT_FOUND" };
    }
    if (!isOpen(current)) {
      return { trip: null, err: "CLOSED" };
    }
    const removed = registry.drop(tripId);
    journal.recordDel(removed);
    return { trip: removed, err: null };
  }

  function invert(entry) {
    if (entry.kind === ADD) {
      registry.drop(entry.tripId);
      return;
    }
    if (entry.kind === DEL) {
      if (entry.before !== null) {
        registry.add(cloneTrip(entry.before));
      }
      return;
    }
    if (entry.kind === PATCH && entry.before !== null) {
      registry.replace(cloneTrip(entry.before));
    }
  }

  function rollback(steps) {
    let applied = 0;
    while (applied < steps) {
      const entry = journal.pop();
      if (entry === null) {
        break;
      }
      invert(entry);
      applied += 1;
    }
    return { applied, depth: journal.depth() };
  }

  function touchScore(tripId) {
    const current = registry.get(tripId);
    if (current === null) {
      return { trip: null, err: "NOT_FOUND" };
    }
    const updated = cloneTrip(current);
    updated.score = computeScore(updated.dist, updated.mins, updated.budget);
    registry.replace(updated);
    return { trip: updated, err: null };
  }

  return { registry, journal, register, update, remove, rollback, touchScore, invert };
}

module.exports = { createEngine };
