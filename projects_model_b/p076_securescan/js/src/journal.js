"use strict";

const { cloneEntity } = require("./domain");

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function recordRegister(scanId) {
    entries.push({ kind: "REGISTER", scanId, payload: null });
  }

  function recordUpdate(scanId, prevRisk, prevStatus) {
    entries.push({ kind: "UPDATE", scanId, payload: { prevRisk, prevStatus } });
  }

  function recordRemove(entity) {
    entries.push({ kind: "REMOVE", scanId: entity.scanId,
      payload: cloneEntity(entity) });
  }

  function rollback(count, registry) {
    let restored = 0;
    for (let step = 0; step < count; step += 1) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        registry.remove(entry.scanId);
      } else if (entry.kind === "UPDATE") {
        const current = registry.get(entry.scanId);
        if (current !== undefined) {
          const prior = cloneEntity(current);
          prior.risk = entry.payload.prevRisk;
          prior.status = entry.payload.prevStatus;
          registry.replace(prior);
        }
      } else if (entry.kind === "REMOVE") {
        registry.add(cloneEntity(entry.payload));
      }
      restored += 1;
    }
    return restored;
  }

  return { depth, recordRegister, recordUpdate, recordRemove, rollback };
}

module.exports = { createJournal };
