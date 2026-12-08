"use strict";

// Mutation journal: snapshot recording and reverse replay.

const { DomainError } = require("./domain");

function createJournal(limit = 1024) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function canRecord() {
    return entries.length < limit;
  }

  function recordRegister(vehicleId) {
    if (!canRecord()) {
      throw new DomainError("CAPACITY");
    }
    entries.push({ kind: "REGISTER", vehicleId, snapshot: null });
  }

  function recordService(snapshot) {
    if (!canRecord()) {
      throw new DomainError("CAPACITY");
    }
    entries.push({ kind: "SERVICE", vehicleId: snapshot.id, snapshot });
  }

  function rollback(steps, repository) {
    if (steps < 1 || steps > entries.length) {
      throw new DomainError("RANGE");
    }
    let reverted = 0;
    while (reverted < steps) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        repository.remove(entry.vehicleId);
      } else {
        repository.replace(entry.snapshot);
      }
      reverted += 1;
    }
    return reverted;
  }

  return { depth, canRecord, recordRegister, recordService, rollback };
}

module.exports = { createJournal };
