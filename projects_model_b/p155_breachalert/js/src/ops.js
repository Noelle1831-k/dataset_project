"use strict";
// Stateful operations with validated mutation policies.

const domain = require("./domain");
const lexer = require("./lexer");
const { JournalLog } = require("./journal");
const { createRegistry } = require("./registry");

const UPDATE_FIELDS = ["asset", "category", "severity", "confidence", "status"];

function createOperations() {
  const registry = createRegistry();
  const journal = new JournalLog();

  function register(parts) {
    if (parts.length !== 6) return { error: "SYNTAX" };
    const ident = parts[1];
    const asset = parts[2];
    const category = parts[3];
    if (!lexer.isAlnumToken(ident, 12)) return { error: "ID" };
    if (!lexer.isAlnumToken(asset, 16)) return { error: "ASSET" };
    if (!domain.validCategory(category)) return { error: "CATEGORY" };
    const severity = lexer.parseIntStrict(parts[4]);
    if (severity === undefined || severity < 1 || severity > 5) {
      return { error: "SEVERITY" };
    }
    const confidence = lexer.parseIntStrict(parts[5]);
    if (confidence === undefined || confidence < 0 || confidence > 10000) {
      return { error: "CONFIDENCE" };
    }
    if (registry.get(ident) !== undefined) return { error: "DUP" };
    const finding = domain.buildFinding(ident, asset, category, severity, confidence);
    journal.record(registry);
    registry.add(finding);
    return { command: "REGISTER", finding };
  }

  function applyField(finding, key, value) {
    if (key === "asset") {
      if (!lexer.isAlnumToken(value, 16)) return "ASSET";
      finding.asset = value;
      return null;
    }
    if (key === "category") {
      if (!domain.validCategory(value)) return "CATEGORY";
      finding.category = value;
      return null;
    }
    if (key === "status") {
      if (!domain.validStatus(value)) return "STATUS";
      finding.status = value;
      return null;
    }
    const parsed = lexer.parseIntStrict(value);
    if (key === "severity") {
      if (parsed === undefined || parsed < 1 || parsed > 5) return "SEVERITY";
      finding.severity = parsed;
    } else {
      if (parsed === undefined || parsed < 0 || parsed > 10000) return "CONFIDENCE";
      finding.confidence = parsed;
    }
    return null;
  }

  function update(parts) {
    if (parts.length < 3) return { error: "SYNTAX" };
    const ident = parts[1];
    const finding = registry.get(ident);
    if (finding === undefined) return { error: "NOTFOUND" };
    const changes = {};
    for (let i = 2; i < parts.length; i += 1) {
      const pair = lexer.parseAssignment(parts[i]);
      if (pair === undefined) return { error: "ARG" };
      if (!UPDATE_FIELDS.includes(pair.key)) return { error: "FIELD" };
      changes[pair.key] = pair.value;
    }
    const updated = domain.copyFinding(finding);
    const keys = Object.keys(changes);
    for (let i = 0; i < keys.length; i += 1) {
      const error = applyField(updated, keys[i], changes[keys[i]]);
      if (error !== null) return { error };
    }
    if (!domain.validTransition(finding.status, updated.status)) {
      return { error: "TRANSITION" };
    }
    updated.score = domain.computeScore(updated.severity, updated.confidence);
    updated.alert = domain.alertActive(updated.severity, updated.confidence);
    journal.record(registry);
    registry.replace(updated, finding.alert);
    return { command: "UPDATE", finding: updated };
  }

  function remove(parts) {
    if (parts.length !== 2) return { error: "SYNTAX" };
    const ident = parts[1];
    const finding = registry.get(ident);
    if (finding === undefined) return { error: "NOTFOUND" };
    if (finding.status !== domain.STATUS_RESOLVED &&
        finding.status !== domain.STATUS_SUPPRESSED) {
      return { error: "STATE" };
    }
    journal.record(registry);
    registry.remove(ident);
    return { command: "REMOVE", finding };
  }

  function rollback(parts) {
    if (parts.length !== 2) return { error: "SYNTAX" };
    const steps = lexer.parseIntStrict(parts[1]);
    if (steps === undefined || steps < 0) return { error: "ARG" };
    if (steps > journal.length()) return { error: "RANGE" };
    journal.rollback(registry, steps);
    return { command: "ROLLBACK", steps };
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperations };
