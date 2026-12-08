"use strict";

const domain = require("./domain");
const journalModule = require("./journal");
const lex = require("./lexer");
const registryModule = require("./registry");

const PRESSURE_WATCH = 1000000000;
const PRESSURE_CRITICAL = 100000000000;

function pressure(total) {
  if (total >= PRESSURE_CRITICAL) {
    return "critical";
  }
  if (total >= PRESSURE_WATCH) {
    return "watch";
  }
  return "ok";
}

function createEngine() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();

  return {
    registry: registry,
    journal: journal,

    register(pairs) {
      const entity = domain.buildEntity(pairs);
      if (registry.get(entity.id) !== undefined) {
        throw new lex.ParseError("EXISTS", "duplicate id");
      }
      const snap = registry.snapshot();
      registry.add(entity);
      journal.push("REGISTER", snap);
      return "OK REGISTER id=" + entity.id + " count=" + registry.count()
        + " total=" + registry.totalBytes();
    },

    update(pairs) {
      if (pairs.id === undefined) {
        throw new lex.ParseError("ARG_REQUIRED", "missing id");
      }
      const id = lex.toId(pairs.id);
      const base = registry.require(id);
      const entity = domain.updatedEntity(base, pairs);
      const snap = registry.snapshot();
      registry.replace(entity);
      journal.push("UPDATE", snap);
      return "OK UPDATE id=" + entity.id + " bytes=" + entity.bytes
        + " files=" + entity.files + " depth=" + entity.depth
        + " tier=" + entity.tier + " status=" + entity.status;
    },

    remove(pairs) {
      if (pairs.id === undefined) {
        throw new lex.ParseError("ARG_REQUIRED", "missing id");
      }
      const id = lex.toId(pairs.id);
      registry.require(id);
      const snap = registry.snapshot();
      const entity = registry.remove(id);
      journal.push("REMOVE", snap);
      return "OK REMOVE id=" + entity.id + " removed=" + entity.bytes
        + " count=" + registry.count() + " total=" + registry.totalBytes();
    },

    rollback(pairs) {
      const raw = pairs.steps === undefined ? "1" : pairs.steps;
      const steps = lex.toInt(raw, "steps", 1, journalModule.JOURNAL_STEPS_MAX);
      const label = journal.rollback(registry, steps);
      return "OK ROLLBACK steps=" + steps + " undone=" + label
        + " count=" + registry.count() + " total=" + registry.totalBytes()
        + " depth=" + journal.depth();
    },
  };
}

module.exports = { PRESSURE_CRITICAL, PRESSURE_WATCH, createEngine, pressure };
