"use strict";

// Stateful domain operations and catalogue capacity policy.
const { DomainError } = require("./domain");
const MAX_FRAMES = 256;

function createOperations(registry, journal) {
  function register(frame) {
    if (registry.count() >= MAX_FRAMES) throw new DomainError("EMPTY");
    if (registry.contains(frame.frameId)) throw new DomainError("CONFLICT");
    journal.record(registry.snapshot());
    registry.add(frame);
    return `OK REGISTER ${frame.frameId} rev=${journal.bump()}`;
  }

  function update(frameId, changes) {
    let candidate = registry.get(frameId);
    for (const change of changes) candidate = candidate.withField(change.key, change.value);
    journal.record(registry.snapshot());
    registry.replace(candidate);
    return `OK UPDATE ${frameId} rev=${journal.bump()}`;
  }

  function remove(frameId) {
    registry.get(frameId);
    journal.record(registry.snapshot());
    registry.remove(frameId);
    return `OK REMOVE ${frameId} rev=${journal.bump()}`;
  }

  function rollback(steps) {
    if (steps < 1 || steps > journal.depth()) throw new DomainError("ROLLBACK_RANGE");
    const restored = journal.rewind(steps);
    registry.restore(restored);
    return `OK ROLLBACK steps=${steps} frames=${registry.count()} rev=${journal.bump()}`;
  }

  function policyBand(frame) {
    const score = frame.score();
    if (score >= 1200) return "studio";
    if (score >= 600) return "portrait";
    return "casual";
  }

  return { register, update, remove, rollback, policyBand };
}

module.exports = { createOperations, MAX_FRAMES };
