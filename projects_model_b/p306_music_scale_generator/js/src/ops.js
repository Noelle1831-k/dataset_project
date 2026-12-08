"use strict";

const { buildEntity, parseRoot, transpose } = require("./domain");
const { createJournal } = require("./journal");
const { boundedInt, idArg, lowerArg, requireKeys, textArg, CommandError } = require("./lexer");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function create(params) {
    requireKeys(params, ["id", "root", "scale", "tempo"], ["id", "root", "scale"]);
    const entityId = idArg(params);
    const root = parseRoot(textArg(params, "root"));
    const scale = lowerArg(params, "scale");
    const tempo = boundedInt(params, "tempo", 40, 240, 100);
    const entity = buildEntity(entityId, root, scale, tempo);
    if (registry.get(entityId) !== undefined) {
      throw new CommandError("DUPLICATE");
    }
    journal.record(registry.snapshot());
    registry.add(entity);
    return { action: "CREATED", entity };
  }

  function applyTranspose(params) {
    requireKeys(params, ["id", "by"], ["id", "by"]);
    const entityId = idArg(params);
    const semitones = boundedInt(params, "by", -24, 24);
    const shifted = transpose(registry.require(entityId), semitones);
    journal.record(registry.snapshot());
    registry.replace(shifted);
    return { action: "TRANSPOSED", entity: shifted, by: semitones };
  }

  function remove(params) {
    requireKeys(params, ["id"], ["id"]);
    const entityId = idArg(params);
    const prior = registry.require(entityId);
    journal.record(registry.snapshot());
    registry.remove(entityId);
    return { action: "REMOVED", entity: prior, remaining: registry.count() };
  }

  function rollback(params) {
    requireKeys(params, ["steps"], ["steps"]);
    const steps = boundedInt(params, "steps", 0, 1000);
    journal.peekSteps(steps);
    for (let index = 0; index < steps; index += 1) {
      registry.restore(journal.restoreLast());
    }
    return { action: "ROLLBACK", steps, entityCount: registry.count() };
  }

  function scaleInventory() {
    return Object.keys(registry.scaleCounts()).sort();
  }

  return { registry, journal, create, transpose: applyTranspose, remove, rollback, scaleInventory };
}

module.exports = { createOperationEngine };
