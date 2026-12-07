"use strict";
// Stateful mutation engine: policy checks, snapshots and command results.

const domain = require("./domain");
const lexer = require("./lexer");

function createEngine(registry, journal) {
  function enforceKeys(pairs, required, optional) {
    for (const key of Object.keys(pairs)) {
      if (!required.includes(key) && !optional.includes(key)) return "E_SYNTAX";
    }
    if (lexer.missingKeys(pairs, required).length > 0) return "E_ARG";
    return "OK";
  }

  function register(pairs) {
    const keyCode = enforceKeys(pairs, domain.REQUIRED, domain.OPTIONAL);
    if (keyCode !== "OK") return { code: keyCode, lines: [] };
    const entryId = pairs.id;
    if (!lexer.validId(entryId) || !lexer.validName(pairs.name)) {
      return { code: "E_SYNTAX", lines: [] };
    }
    const values = {
      id: entryId, kind: pairs.kind, name: pairs.name, cycle: pairs.cycle,
      month: 0, status: domain.STATUS_ACTIVE,
    };
    for (const key of ["amount", "day"]) {
      const decoded = lexer.decodeInt(pairs[key]);
      if (decoded.code !== "OK") return { code: decoded.code, lines: [] };
      values[key] = decoded.value;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "month")) {
      const decoded = lexer.decodeInt(pairs.month);
      if (decoded.code !== "OK") return { code: decoded.code, lines: [] };
      values.month = decoded.value;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "status")) values.status = pairs.status;
    const built = domain.buildEntry(values);
    if (built.code !== "OK") return { code: built.code, lines: [] };
    const snapshot = registry.snapshot();
    const added = registry.add(built.entry);
    if (added !== "OK") return { code: added, lines: [] };
    journal.record(snapshot, "REGISTER", entryId);
    return {
      code: "OK",
      lines: ["OK REGISTER id=" + entryId + " total=" + registry.count()],
    };
  }

  function update(pairs) {
    const keyCode = enforceKeys(pairs, ["id", "field", "value"], []);
    if (keyCode !== "OK") return { code: keyCode, lines: [] };
    const entryId = pairs.id;
    if (!lexer.validId(entryId)) return { code: "E_SYNTAX", lines: [] };
    const entry = registry.get(entryId);
    if (entry === null) return { code: "E_NOTFOUND", lines: [] };
    const field = pairs.field;
    if (!domain.FIELDS.includes(field)) return { code: "E_ARG", lines: [] };
    const raw = pairs.value;
    let value = raw;
    if (field === "name") {
      if (!lexer.validName(raw)) return { code: "E_SYNTAX", lines: [] };
    } else if (["amount", "day", "month"].includes(field)) {
      const decoded = lexer.decodeInt(raw);
      if (decoded.code !== "OK") return { code: decoded.code, lines: [] };
      value = decoded.value;
    }
    const patched = domain.applyPatch(entry, field, value);
    if (patched.code !== "OK") return { code: patched.code, lines: [] };
    const snapshot = registry.snapshot();
    registry.replace(patched.entry);
    journal.record(snapshot, "UPDATE", entryId);
    return {
      code: "OK",
      lines: ["OK UPDATE id=" + entryId + " field=" + field + " value=" + raw],
    };
  }

  function remove(pairs) {
    const keyCode = enforceKeys(pairs, ["id"], []);
    if (keyCode !== "OK") return { code: keyCode, lines: [] };
    const entryId = pairs.id;
    if (!lexer.validId(entryId)) return { code: "E_SYNTAX", lines: [] };
    if (!registry.contains(entryId)) return { code: "E_NOTFOUND", lines: [] };
    const snapshot = registry.snapshot();
    registry.remove(entryId);
    journal.record(snapshot, "REMOVE", entryId);
    return {
      code: "OK",
      lines: ["OK REMOVE id=" + entryId + " total=" + registry.count()],
    };
  }

  function rollback(pairs) {
    const keyCode = enforceKeys(pairs, ["n"], []);
    if (keyCode !== "OK") return { code: keyCode, lines: [] };
    const decoded = lexer.decodeInt(pairs.n);
    if (decoded.code !== "OK") return { code: decoded.code, lines: [] };
    if (decoded.value < 1) return { code: "E_RANGE", lines: [] };
    if (journal.depth() === 0) return { code: "E_EMPTY", lines: [] };
    const snapshot = journal.target(decoded.value);
    if (snapshot === null) return { code: "E_RANGE", lines: [] };
    registry.restore(snapshot);
    return {
      code: "OK",
      lines: ["OK ROLLBACK steps=" + decoded.value + " total=" + registry.count()],
    };
  }

  return { register, update, remove, rollback };
}

module.exports = { createEngine };
