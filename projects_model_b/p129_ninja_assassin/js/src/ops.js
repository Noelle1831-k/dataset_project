"use strict";

const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { LexError, parseUint, parseSigned, parseId, parseZone, parseChoice, validateKeys } = require("./lexer");

const REGISTER_KEYS = new Set(["id", "zone", "threat", "stealth", "bounty"]);
const UPDATE_KEYS = new Set(["id", "threat", "stealth", "bounty", "status"]);

function createOperations() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    validateKeys(tokens, REGISTER_KEYS, REGISTER_KEYS);
    const id = parseId(tokens.id);
    if (registry.has(id)) throw new LexError("EXISTS");
    const target = domain.makeTarget(id, parseZone(tokens.zone), parseUint(tokens.threat, 0, 1000),
      parseUint(tokens.stealth, 0, 1000), parseUint(tokens.bounty, 1, 999999));
    registry.add(target);
    journal.record(id, "REGISTER", null, domain.cloneTarget(target));
    return [`OK REGISTER id=${id} count=${registry.count()}`];
  }

  function update(tokens) {
    validateKeys(tokens, new Set(["id"]), UPDATE_KEYS);
    const id = parseId(tokens.id);
    const before = registry.get(id);
    if (before === null) throw new LexError("NOTFOUND");
    const hasPatch = ["threat", "stealth", "bounty", "status"].some((key) =>
      Object.prototype.hasOwnProperty.call(tokens, key));
    if (!hasPatch) throw new LexError("ARG");
    const deltas = {};
    deltas.threat = tokens.threat === undefined ? 0 : parseSigned(tokens.threat, -1000, 1000);
    deltas.stealth = tokens.stealth === undefined ? 0 : parseSigned(tokens.stealth, -1000, 1000);
    deltas.bounty = tokens.bounty === undefined ? 0 : parseSigned(tokens.bounty, -999998, 999998);
    const status = tokens.status === undefined ? null :
      parseChoice(tokens.status, new Set(["ACTIVE", "NEUTRALIZED", "EVADED"]));
    const after = domain.applyPatch(before, deltas, status);
    registry.put(after);
    journal.record(id, "UPDATE", domain.cloneTarget(before), domain.cloneTarget(after));
    const lines = [`OK UPDATE id=${id} threat=${after.threat} stealth=${after.stealth} bounty=${after.bounty} status=${after.status}`];
    if (after.threat >= 800) lines.push(`ALERT HIGH_THREAT id=${id} threat=${after.threat}`);
    if (after.stealth >= 900) lines.push(`ALERT GHOST_PROTOCOL id=${id} stealth=${after.stealth}`);
    return lines;
  }

  function remove(tokens) {
    validateKeys(tokens, new Set(["id"]), new Set(["id"]));
    const id = parseId(tokens.id);
    const before = registry.get(id);
    if (before === null) throw new LexError("NOTFOUND");
    registry.remove(id);
    journal.record(id, "REMOVE", domain.cloneTarget(before), null);
    return [`OK REMOVE id=${id} count=${registry.count()}`];
  }

  function rollback(tokens) {
    validateKeys(tokens, new Set(["steps"]), new Set(["steps"]));
    const steps = parseUint(tokens.steps, 1, 100);
    if (!journal.hasEntries()) throw new LexError("EMPTY");
    if (steps > journal.depth()) throw new LexError("RANGE");
    const batch = journal.take(steps);
    for (let index = batch.length - 1; index >= 0; index -= 1) {
      const entry = batch[index];
      if (entry.before === null) registry.remove(entry.ident);
      else registry.put(domain.cloneTarget(entry.before));
    }
    return [`OK ROLLBACK steps=${steps} undone=${batch.length} count=${registry.count()} journal=${journal.depth()}`];
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperations };
