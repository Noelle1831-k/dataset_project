"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const CREATE_KEYS = ["id", "name", "species", "head", "body", "wings", "tail", "pattern", "hue"];
const EVOLVE_KEYS = ["id", "part"];
const REMOVE_KEYS = ["id"];
const ROLLBACK_KEYS = ["steps"];

function createOperationEngine(registry, journal) {
  function create(fields) {
    lexer.requireKeys(fields, CREATE_KEYS);
    const cid = lexer.textField(fields, "id");
    const name = lexer.textField(fields, "name");
    const species = lexer.textField(fields, "species");
    const head = lexer.boundedInt(fields, "head", domain.TIER_MIN, domain.TIER_MAX);
    const body = lexer.boundedInt(fields, "body", domain.TIER_MIN, domain.TIER_MAX);
    const wings = lexer.boundedInt(fields, "wings", domain.TIER_MIN, domain.TIER_MAX);
    const tail = lexer.boundedInt(fields, "tail", domain.TIER_MIN, domain.TIER_MAX);
    const pattern = lexer.boundedInt(fields, "pattern", 0, domain.PATTERN_MAX);
    const hue = lexer.boundedInt(fields, "hue", 0, domain.HUE_MAX);
    if (!lexer.tokenOk(cid) || !lexer.tokenOk(name)) {
      throw lexer.makeError("ARG");
    }
    if (!domain.speciesKnown(species)) {
      throw lexer.makeError("ARG");
    }
    if (registry.has(cid)) {
      throw lexer.makeError("DUP");
    }
    if (registry.isFull()) {
      throw lexer.makeError("FULL");
    }
    const creature = domain.createCreature(cid, name, species, head, body, wings,
      tail, pattern, hue);
    journal.record(registry.snapshot());
    registry.add(creature);
    return [`OK CREATE id=${cid} score=${domain.score(creature)}`];
  }

  function evolve(fields) {
    lexer.requireKeys(fields, EVOLVE_KEYS);
    const cid = lexer.textField(fields, "id");
    const part = lexer.textField(fields, "part");
    if (!lexer.tokenOk(cid) || !domain.partKnown(part)) {
      throw lexer.makeError("ARG");
    }
    const creature = registry.get(cid);
    if (creature === undefined) {
      throw lexer.makeError("NOTFOUND");
    }
    if (domain.partTier(creature, part) >= domain.TIER_MAX) {
      throw lexer.makeError("RANGE");
    }
    journal.record(registry.snapshot());
    domain.raiseTier(creature, part);
    return [`OK EVOLVE id=${cid} part=${part} tier=${domain.partTier(creature, part)} `
      + `score=${domain.score(creature)}`];
  }

  function remove(fields) {
    lexer.requireKeys(fields, REMOVE_KEYS);
    const cid = lexer.textField(fields, "id");
    if (!lexer.tokenOk(cid)) {
      throw lexer.makeError("ARG");
    }
    if (!registry.has(cid)) {
      throw lexer.makeError("NOTFOUND");
    }
    journal.record(registry.snapshot());
    registry.remove(cid);
    return [`OK REMOVE id=${cid}`];
  }

  function rollback(fields) {
    lexer.requireKeys(fields, ROLLBACK_KEYS);
    const steps = lexer.boundedInt(fields, "steps", 1, 64);
    const { snapshots, undone } = journal.undo(steps);
    for (const state of snapshots) {
      registry.restore(state);
    }
    return [`OK ROLLBACK undone=${undone} remaining=${journal.depth()}`];
  }

  return { create, evolve, remove, rollback, registry, journal };
}

module.exports = {
  CREATE_KEYS,
  EVOLVE_KEYS,
  REMOVE_KEYS,
  ROLLBACK_KEYS,
  createOperationEngine,
};
