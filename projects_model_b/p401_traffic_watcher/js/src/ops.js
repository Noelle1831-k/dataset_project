// Stateful mutation operations and repository/journal policy.
const { ensureKeys, decodeId, decodeName, decodeInt } = require("./lexer");
const { buildSegment, withObservation } = require("./domain");
const { actionLine } = require("./metrics");

const REGISTER_KEYS = new Set(["id", "name", "speed", "flow", "occ"]);
const UPDATE_KEYS = new Set(["id", "speed", "flow", "occ"]);
const REMOVE_KEYS = new Set(["id"]);
const ROLLBACK_KEYS = new Set(["steps"]);

function createOperationEngine(registry, journal) {
  function register(params) {
    ensureKeys(params, REGISTER_KEYS);
    const segment = buildSegment(
      decodeId(params),
      decodeName(params),
      decodeInt(params, "speed", null, 0, 200, true),
      decodeInt(params, "flow", null, 0, 10000, true),
      decodeInt(params, "occ", null, 0, 10000, true),
    );
    registry.add(segment);
    journal.record("REGISTER", segment);
    return { ok: true, lines: [actionLine("REGISTER", segment)] };
  }

  function update(params) {
    ensureKeys(params, UPDATE_KEYS);
    const segmentId = decodeId(params);
    const previous = registry.get(segmentId);
    if (previous === undefined) {
      throw Object.assign(new Error("NOT_FOUND"), { code: "NOT_FOUND" });
    }
    const fresh = withObservation(
      previous,
      decodeInt(params, "speed", null, 0, 200, true),
      decodeInt(params, "flow", null, 0, 10000, true),
      decodeInt(params, "occ", null, 0, 10000, true),
    );
    registry.restore(fresh);
    journal.record("UPDATE", previous);
    return { ok: true, lines: [actionLine("UPDATE", fresh)] };
  }

  function remove(params) {
    ensureKeys(params, REMOVE_KEYS);
    const segmentId = decodeId(params);
    const previous = registry.get(segmentId);
    if (previous === undefined) {
      throw Object.assign(new Error("NOT_FOUND"), { code: "NOT_FOUND" });
    }
    registry.remove(segmentId);
    journal.record("REMOVE", previous);
    return { ok: true, lines: ["OK REMOVE id=" + segmentId] };
  }

  function rollback(params) {
    ensureKeys(params, ROLLBACK_KEYS);
    const steps = decodeInt(params, "steps", null, 1, 8, true);
    const result = journal.replay(registry, steps);
    return {
      ok: true,
      lines: ["OK ROLLBACK applied=" + result.applied +
        " remaining=" + result.remaining],
    };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
