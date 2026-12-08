"use strict";

const {
  LexFailure,
  parseDirection,
  parseInteger,
  parsePair,
} = require("./lexer");
const { buildEntity, sameEntity, strength, withChanges } = require("./domain");
const { createJournal } = require("./journal");

const UPDATE_KEYS = ["color", "opacity", "position", "direction"];

function alertTag(entity) {
  if (entity.opacity === 0) return "TRANSPARENT";
  if (entity.opacity === 10000) return "OPAQUE";
  if (entity.position === 0) return "LEADING";
  if (entity.position === 10000) return "TRAILING";
  return "NORMAL";
}

function parseChanges(tokens) {
  if (tokens.length === 0) {
    throw new LexFailure("NO_CHANGES");
  }
  const changes = {};
  const seen = new Set();
  for (const token of tokens) {
    const [key, value] = parsePair(token);
    if (!UPDATE_KEYS.includes(key)) {
      throw new LexFailure("BAD_KEY");
    }
    if (seen.has(key)) {
      throw new LexFailure("DUP_KEY");
    }
    seen.add(key);
    if (key === "direction") {
      changes[key] = parseDirection(value);
    } else if (key === "color") {
      changes[key] = value;
    } else {
      changes[key] = parseInteger(value, 0, 10000);
    }
  }
  return changes;
}

function createOperationEngine(registry) {
  const journal = createJournal();

  function create(tokens) {
    if (tokens.length !== 5) throw new LexFailure("BAD_ARITY");
    const entity = buildEntity(tokens[0], tokens[1],
      parseInteger(tokens[2], 0, 10000),
      parseInteger(tokens[3], 0, 10000), tokens[4]);
    registry.add(entity);
    journal.record("create", entity, null);
    return `CREATED id=${entity.ident} strength=${strength(entity)} alert=${alertTag(entity)}`;
  }

  function update(tokens) {
    if (tokens.length < 2) throw new LexFailure("BAD_ARITY");
    const current = registry.get(tokens[0]);
    const updated = withChanges(current, parseChanges(tokens.slice(1)));
    if (sameEntity(current, updated)) throw new LexFailure("NOCHANGE");
    registry.replace(updated);
    journal.record("update", updated, current);
    return `UPDATED id=${updated.ident} strength=${strength(updated)} alert=${alertTag(updated)}`;
  }

  function remove(tokens) {
    if (tokens.length !== 1) throw new LexFailure("BAD_ARITY");
    const entity = registry.get(tokens[0]);
    registry.remove(entity.ident);
    journal.record("remove", entity, entity);
    return `REMOVED id=${entity.ident} remaining=${registry.size()}`;
  }

  function rollback(tokens) {
    if (tokens.length !== 1) throw new LexFailure("BAD_ARITY");
    const amount = parseInteger(tokens[0], 0, 1000000);
    const applied = journal.rollback(registry, amount);
    return `ROLLBACK applied=${applied} remaining=${journal.remaining()}`;
  }

  return { registry, journal, create, update, remove, rollback };
}

module.exports = { alertTag, parseChanges, createOperationEngine };
