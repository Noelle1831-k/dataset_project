"use strict";

const {
  LexError, decodeId, parsePairs, requireKeys,
} = require("./lexer");
const { buildEntity, decodeField, applyField, UPDATE_FIELDS } = require("./domain");

const REGISTER_KEYS = ["id", "name", "kind", "ra", "dec", "mag"];
const UPDATE_KEYS = ["id", "field", "value"];

function renderValue(value) {
  return typeof value === "string" ? value : String(value);
}

function createEngine(registry, journal) {
  function register(tokens) {
    const pairs = requireKeys(parsePairs(tokens, REGISTER_KEYS), REGISTER_KEYS);
    const ent = buildEntity(pairs);
    if (registry.get(ent.oid) !== null) {
      throw new LexError("DUP");
    }
    if (registry.isFull()) {
      throw new LexError("CAPACITY");
    }
    registry.insert(ent);
    journal.recordInsert(ent.oid);
    return ["OK REGISTER id=" + ent.oid + " count=" + registry.size()];
  }

  function update(tokens) {
    const pairs = requireKeys(parsePairs(tokens, UPDATE_KEYS), UPDATE_KEYS);
    const oid = decodeId(pairs.id);
    const field = pairs.field;
    if (UPDATE_FIELDS.indexOf(field) === -1) {
      throw new LexError("ARG");
    }
    const ent = registry.get(oid);
    if (ent === null) {
      throw new LexError("NOT_FOUND");
    }
    const value = decodeField(field, pairs.value);
    const patched = applyField(ent, field, value);
    journal.recordPatch(ent);
    registry.replace(patched);
    return ["OK UPDATE id=" + oid + " field=" + field + " value=" + renderValue(value)];
  }

  function remove(tokens) {
    const pairs = requireKeys(parsePairs(tokens, ["id"]), ["id"]);
    const oid = decodeId(pairs.id);
    const ent = registry.get(oid);
    if (ent === null) {
      throw new LexError("NOT_FOUND");
    }
    journal.recordDelete(ent);
    registry.drop(oid);
    return ["OK REMOVE id=" + oid + " count=" + registry.size()];
  }

  function rollback(tokens) {
    return journal.rollback(tokens);
  }

  return { register, update, remove, rollback };
}

module.exports = { createEngine, REGISTER_KEYS, UPDATE_KEYS, renderValue };
