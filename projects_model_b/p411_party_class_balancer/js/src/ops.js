"use strict";

const domain = require("./domain");
const { decodeInt, tokenCount, validId } = require("./lexer");

// Mutation handlers enforce validation before touching registry or journal.
function createOperationEngine(registry, journal) {
  function register(tokens) {
    if (!tokenCount(tokens, 6)) {
      return ["ERR SYNTAX"];
    }
    const id = tokens[1];
    const role = tokens[2];
    if (!validId(id) || !domain.isRole(role)) {
      return ["ERR BAD_ARG"];
    }
    const power = decodeInt(tokens[3], 0, domain.MAX_POWER);
    const synergy = decodeInt(tokens[4], 0, domain.MAX_SYNERGY);
    const cost = decodeInt(tokens[5], domain.MIN_COST, domain.MAX_COST);
    if (power === undefined || synergy === undefined || cost === undefined) {
      return ["ERR BAD_ARG"];
    }
    if (registry.get(id) !== undefined) {
      return ["ERR DUP_ID"];
    }
    journal.record(registry, "register " + id);
    registry.add(domain.buildEntry(id, role, power, synergy, cost));
    return ["OK REGISTER " + id];
  }

  function update(tokens) {
    if (!tokenCount(tokens, 4)) {
      return ["ERR SYNTAX"];
    }
    const id = tokens[1];
    const field = tokens[2].toLowerCase();
    const rawValue = tokens[3];
    if (!validId(id)) {
      return ["ERR BAD_ARG"];
    }
    if (!["role", "power", "synergy", "cost"].includes(field)) {
      return ["ERR SYNTAX"];
    }
    const entry = registry.get(id);
    if (entry === undefined) {
      return ["ERR NOT_FOUND"];
    }
    let value;
    if (field === "role") {
      if (!domain.isRole(rawValue)) {
        return ["ERR BAD_ARG"];
      }
      value = rawValue;
    } else if (field === "power") {
      value = decodeInt(rawValue, 0, domain.MAX_POWER);
    } else if (field === "synergy") {
      value = decodeInt(rawValue, 0, domain.MAX_SYNERGY);
    } else {
      value = decodeInt(rawValue, domain.MIN_COST, domain.MAX_COST);
    }
    if (value === undefined) {
      return ["ERR BAD_ARG"];
    }
    journal.record(registry, "update " + id);
    const updated = domain.buildEntry(entry.id, entry.role, entry.power, entry.synergy, entry.cost);
    updated[field] = value;
    registry.replace(updated);
    return ["OK UPDATE " + id + " " + field + " " + value];
  }

  function remove(tokens) {
    if (!tokenCount(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    const id = tokens[1];
    if (!validId(id)) {
      return ["ERR BAD_ARG"];
    }
    if (registry.get(id) === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry, "remove " + id);
    registry.remove(id);
    return ["OK REMOVE " + id];
  }

  function rollback(tokens) {
    if (!tokenCount(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    const amount = decodeInt(tokens[1], 1, 1000000);
    if (amount === undefined) {
      return ["ERR BAD_ARG"];
    }
    if (journal.depth() === 0) {
      return ["ERR EMPTY_JOURNAL"];
    }
    const applied = journal.rollback(registry, amount);
    return ["OK ROLLBACK " + applied];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
