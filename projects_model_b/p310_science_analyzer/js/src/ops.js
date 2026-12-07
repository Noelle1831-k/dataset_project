"use strict";

const {
  LexError, ensureKeys, parseIdentifier, parseInteger, parseChoice
} = require("./lexer");
const { WEIGHT_MIN, WEIGHT_MAX, createSample, changedSample } = require("./domain");

function createOperationEngine(registry, journal) {
  function register(pairs) {
    ensureKeys(pairs, ["id", "group", "value"], ["weight"]);
    const sampleId = parseIdentifier(pairs.id, 32);
    const group = parseIdentifier(pairs.group, 24);
    const value = parseInteger(pairs.value, -1000000, 1000000);
    const weight = parseInteger(pairs.weight === undefined ? "1" : pairs.weight, WEIGHT_MIN, WEIGHT_MAX);
    if (registry.contains(sampleId)) throw new LexError("DUPLICATE");
    const sample = createSample(sampleId, group, value, weight);
    registry.add(sample);
    journal.recordRegister(sample);
    return "OK REGISTERED id=" + sampleId + " score=" + sample.score;
  }

  function update(pairs) {
    ensureKeys(pairs, ["id"], ["value", "weight"]);
    if (pairs.value === undefined && pairs.weight === undefined) throw new LexError("ARG");
    const sampleId = parseIdentifier(pairs.id, 32);
    const current = registry.get(sampleId);
    if (current === undefined) throw new LexError("NOT_FOUND");
    const nextValue = pairs.value === undefined ? current.value :
      parseInteger(pairs.value, -1000000, 1000000);
    const nextWeight = pairs.weight === undefined ? current.weight :
      parseInteger(pairs.weight, WEIGHT_MIN, WEIGHT_MAX);
    const replacement = changedSample(current, nextValue, nextWeight);
    registry.replace(replacement);
    journal.recordUpdate(current, replacement);
    return "OK UPDATED id=" + sampleId + " value=" + replacement.value +
      " weight=" + replacement.weight + " score=" + replacement.score;
  }

  function remove(pairs) {
    ensureKeys(pairs, ["id"]);
    const sampleId = parseIdentifier(pairs.id, 32);
    const current = registry.get(sampleId);
    if (current === undefined) throw new LexError("NOT_FOUND");
    registry.remove(sampleId);
    journal.recordRemove(current);
    return "OK REMOVED id=" + sampleId;
  }

  function rollback(pairs) {
    ensureKeys(pairs, ["n"]);
    const count = parseInteger(pairs.n, 1, 100000);
    const available = journal.length();
    if (available === 0) throw new LexError("EMPTY");
    if (count > available) throw new LexError("ROLLBACK");
    const undone = journal.replayUndo(count, registry);
    return "OK ROLLBACK undone=" + undone + " count=" + registry.size();
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
