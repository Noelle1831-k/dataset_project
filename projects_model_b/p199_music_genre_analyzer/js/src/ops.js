"use strict";

const { createTrack, rangesValid, withUpdates } = require("./domain");

function createOperations(registry, journal) {
  function register(id, genre, confidence, energy, tempo) {
    if (!rangesValid(confidence, energy, tempo)) {
      return { ok: false, line: "ERR RANGE" };
    }
    if (registry.get(id) !== undefined) {
      return { ok: false, line: "ERR DUP_ID" };
    }
    registry.add(createTrack(id, genre, confidence, energy, tempo));
    journal.record("REGISTER", id);
    return { ok: true, line: `OK REGISTERED ${id} ${genre} ${confidence}` };
  }

  function update(id, changes) {
    const track = registry.get(id);
    if (track === undefined) {
      return { ok: false, line: "ERR NOT_FOUND" };
    }
    const candidate = withUpdates(track, changes);
    if (!rangesValid(candidate.confidence, candidate.energy, candidate.tempo)) {
      return { ok: false, line: "ERR RANGE" };
    }
    registry.replace(candidate);
    journal.record("UPDATE", id, track);
    return {
      ok: true,
      line: `OK UPDATED ${id} ${candidate.confidence} ${candidate.energy} ${candidate.tempo}`,
    };
  }

  function remove(id) {
    const track = registry.remove(id);
    if (track === undefined) {
      return { ok: false, line: "ERR NOT_FOUND" };
    }
    journal.record("REMOVE", id, track);
    return { ok: true, line: `OK REMOVED ${id}` };
  }

  function rollback() {
    const entry = journal.pop();
    if (entry === null) {
      return { ok: false, line: "ERR EMPTY" };
    }
    if (entry.operation === "REGISTER") {
      registry.remove(entry.id);
    } else if (entry.operation === "UPDATE") {
      registry.replace(entry.prior);
    } else if (entry.operation === "REMOVE") {
      registry.putBack(entry.prior);
    }
    return { ok: true, line: `OK ROLLBACK ${entry.operation} ${entry.id}` };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
