"use strict";

const { STATUSES, buildEntity, cloneEntity, isValidToken } = require("./domain");
const { parseInteger, parseChoice } = require("./lexer");

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function createOperationEngine(registry, journal) {
  function register(fields) {
    for (const key of ["id", "name", "kind", "risk"]) {
      if (!hasField(fields, key)) {
        return { ok: false, line: "ERR MISSING_FIELD" };
      }
    }
    const riskResult = parseInteger(fields.risk, 0, 100);
    if (riskResult.code !== null) {
      return { ok: false, line: "ERR " + riskResult.code };
    }
    const built = buildEntity({
      id: fields.id,
      name: fields.name,
      kind: fields.kind,
      risk: riskResult.value,
      seq: registry.takeSeq(),
    });
    if (built.code !== null) {
      return { ok: false, line: "ERR " + built.code };
    }
    if (!registry.add(built.entity)) {
      return { ok: false, line: "ERR DUPLICATE_ID" };
    }
    journal.recordRegister(built.entity.ident);
    return {
      ok: true,
      line: `OK REGISTER id=${built.entity.ident} risk=${built.entity.risk} status=active`,
    };
  }

  function update(fields) {
    if (!hasField(fields, "id")) {
      return { ok: false, line: "ERR MISSING_FIELD" };
    }
    const current = registry.get(fields.id);
    if (current === undefined) {
      return { ok: false, line: "ERR NOT_FOUND" };
    }
    if (Object.keys(fields).length === 1) {
      return { ok: false, line: "ERR NO_CHANGES" };
    }
    const candidate = cloneEntity(current);
    if (hasField(fields, "risk")) {
      const result = parseInteger(fields.risk, 0, 100);
      if (result.code !== null) {
        return { ok: false, line: "ERR " + result.code };
      }
      candidate.risk = result.value;
    }
    if (hasField(fields, "status")) {
      const result = parseChoice(fields.status, STATUSES);
      if (result.code !== null) {
        return { ok: false, line: "ERR BAD_STATUS" };
      }
      candidate.status = result.value;
    }
    if (hasField(fields, "name")) {
      if (!isValidToken(fields.name, 28)) {
        return { ok: false, line: "ERR BAD_NAME" };
      }
      candidate.name = fields.name;
    }
    journal.recordMutation(current);
    registry.put(candidate);
    return {
      ok: true,
      line: `OK UPDATE id=${candidate.ident} risk=${candidate.risk} status=${candidate.status}`,
    };
  }

  function quarantine(fields) {
    if (!hasField(fields, "id")) {
      return { ok: false, line: "ERR MISSING_FIELD" };
    }
    const current = registry.get(fields.id);
    if (current === undefined) {
      return { ok: false, line: "ERR NOT_FOUND" };
    }
    if (current.status === "removed") {
      return { ok: false, line: "ERR INVALID_STATE" };
    }
    if (current.status === "quarantined") {
      return { ok: false, line: "ERR ALREADY_QUARANTINED" };
    }
    journal.recordMutation(current);
    const candidate = cloneEntity(current);
    candidate.status = "quarantined";
    registry.put(candidate);
    return {
      ok: true,
      line: `OK QUARANTINE id=${candidate.ident} status=quarantined`,
    };
  }

  function rollback(fields) {
    if (!hasField(fields, "count")) {
      return { ok: false, line: "ERR MISSING_FIELD" };
    }
    const result = parseInteger(fields.count, 1, 1000);
    if (result.code !== null) {
      return { ok: false, line: "ERR " + result.code };
    }
    const replay = journal.replay(registry, result.value);
    if (replay.code !== null) {
      return { ok: false, line: "ERR " + replay.code };
    }
    return {
      ok: true,
      line: `OK ROLLBACK restored=${replay.restored} remaining=${journal.size()}`,
    };
  }

  return { register, update, quarantine, rollback };
}

module.exports = { createOperationEngine };
