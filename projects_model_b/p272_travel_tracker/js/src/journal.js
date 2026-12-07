"use strict";

const { copyTrip } = require("./domain");

function createJournal() {
  const entries = [];

  function recordAdd(trip) {
    entries.push({ kind: "add", tripId: trip.id, snapshot: null });
  }

  function recordUpdate(before) {
    entries.push({ kind: "update", tripId: before.id, snapshot: copyTrip(before) });
  }

  function recordRemove(before) {
    entries.push({ kind: "remove", tripId: before.id, snapshot: copyTrip(before) });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) return "EMPTY";
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      if (entry.kind === "add") registry.restore(entry.tripId, null);
      else registry.restore(entry.tripId, entry.snapshot);
    }
    return "";
  }

  return { recordAdd, recordUpdate, recordRemove, depth, rollback };
}

module.exports = { createJournal };
