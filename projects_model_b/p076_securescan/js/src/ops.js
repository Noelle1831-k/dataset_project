"use strict";

const { createEntity, threatIndex, severity, validCategory,
  validStatus } = require("./domain");
const { parseBounded, splitKv, validId, validTarget } = require("./lexer");

const MAX_SIZE = 1048576;

function createEngine(registry, journal) {
  function failure(code) {
    return { ok: false, err: code };
  }

  function success(line) {
    return { ok: true, lines: [line] };
  }

  function register(tokens) {
    if (tokens.length !== 6) {
      return failure("SYNTAX");
    }
    const [, scanId, target, riskRaw, category, sizeRaw] = tokens;
    if (!validId(scanId)) {
      return failure("BAD_ID");
    }
    if (!validTarget(target)) {
      return failure("BAD_TARGET");
    }
    const risk = parseBounded(riskRaw, 0, 1000);
    if (risk === null) {
      return failure("BAD_RISK");
    }
    if (!validCategory(category)) {
      return failure("BAD_CATEGORY");
    }
    const sizeKb = parseBounded(sizeRaw, 0, MAX_SIZE);
    if (sizeKb === null) {
      return failure("BAD_SIZE");
    }
    if (registry.exists(scanId)) {
      return failure("DUP_ID");
    }
    registry.add(createEntity(scanId, target, risk, category, sizeKb));
    journal.recordRegister(scanId);
    return success("OK REGISTER " + scanId + " risk=" + risk +
      " threat=" + threatIndex(risk, category) +
      " severity=" + severity(risk));
  }

  function update(tokens) {
    if (tokens.length < 3) {
      return failure("SYNTAX");
    }
    const scanId = tokens[1];
    if (!validId(scanId)) {
      return failure("BAD_ID");
    }
    if (!registry.exists(scanId)) {
      return failure("NO_ID");
    }
    const fields = {};
    for (let index = 2; index < tokens.length; index += 1) {
      const pair = splitKv(tokens[index]);
      if (pair === null) {
        return failure("BAD_ARG");
      }
      const [key, value] = pair;
      if ((key !== "risk" && key !== "status") ||
          Object.prototype.hasOwnProperty.call(fields, key)) {
        return failure("BAD_FIELD");
      }
      fields[key] = value;
    }
    const entity = registry.get(scanId);
    let risk = entity.risk;
    let status = entity.status;
    if (Object.prototype.hasOwnProperty.call(fields, "risk")) {
      risk = parseBounded(fields.risk, 0, 1000);
      if (risk === null) {
        return failure("BAD_RISK");
      }
    }
    if (Object.prototype.hasOwnProperty.call(fields, "status")) {
      status = fields.status;
      if (!validStatus(status)) {
        return failure("BAD_STATUS");
      }
    }
    if (status === "QUARANTINED" && risk < 600) {
      return failure("POLICY");
    }
    if (entity.status === "CLEARED" && status !== "CLEARED") {
      return failure("POLICY");
    }
    const previousRisk = entity.risk;
    const previousStatus = entity.status;
    const updated = createEntity(entity.scanId, entity.target, risk,
      entity.category, entity.sizeKb, status);
    registry.replace(updated);
    journal.recordUpdate(scanId, previousRisk, previousStatus);
    return success("OK UPDATE " + scanId + " risk=" + risk +
      " status=" + status + " threat=" + threatIndex(risk, entity.category));
  }

  function remove(tokens) {
    if (tokens.length !== 2) {
      return failure("SYNTAX");
    }
    const scanId = tokens[1];
    if (!validId(scanId)) {
      return failure("BAD_ID");
    }
    const entity = registry.remove(scanId);
    if (entity === null) {
      return failure("NO_ID");
    }
    journal.recordRemove(entity);
    return success("OK REMOVE " + scanId + " total=" + registry.count());
  }

  function rollback(tokens) {
    if (tokens.length > 2) {
      return failure("SYNTAX");
    }
    const count = tokens.length === 1
      ? 1 : parseBounded(tokens[1], 1, 100000);
    if (count === null) {
      return failure("BAD_ARG");
    }
    if (count > journal.depth()) {
      return failure("RANGE");
    }
    const restored = journal.rollback(count, registry);
    return success("ROLLBACK n=" + count + " restored=" + restored +
      " remaining=" + journal.depth());
  }

  return { register, update, remove, rollback };
}

module.exports = { createEngine };
