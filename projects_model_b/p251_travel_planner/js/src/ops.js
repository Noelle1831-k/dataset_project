"use strict";
// Stateful trip operations: registration, mutation, deletion and rollback.

const { MAX_BUDGET, MAX_DISTANCE, MAX_PRIORITY, DomainError, buildRoute, describe } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal, HISTORY_CAP } = require("./journal");
const {
  allowOnly, hasAll, parseId, parseCode, parseMode, parseIntField, optionalText,
} = require("./lexer");

const CREATE_KEYS = ["id", "from", "to", "mode", "distance", "budget", "priority"];
const UPDATE_KEYS = ["id", "from", "to", "mode", "distance", "budget", "priority"];

function createEngine() {
  return { registry: createRegistry(), journal: createJournal() };
}

function applyCreate(engine, fields) {
  allowOnly(fields, CREATE_KEYS);
  hasAll(fields, ["id", "from", "to", "mode", "distance", "budget"]);
  const rid = parseId(fields, "id");
  const origin = parseCode(fields, "from");
  const dest = parseCode(fields, "to");
  const mode = parseMode(fields, "mode", null);
  const distance = parseIntField(fields, "distance", 0, MAX_DISTANCE);
  const budget = parseIntField(fields, "budget", 0, MAX_BUDGET);
  const priority = parseIntField(fields, "priority", 0, MAX_PRIORITY, 50);
  const route = buildRoute(rid, origin, dest, mode, distance, budget, priority);
  if (engine.registry.has(rid)) throw new DomainError("DUPLICATE");
  engine.journal.push(engine.registry);
  engine.registry.add(route);
  return ["OK ROUTE " + describe(route)];
}

function applyUpdate(engine, fields) {
  allowOnly(fields, UPDATE_KEYS);
  const rid = parseId(fields, "id");
  const current = engine.registry.get(rid);
  if (Object.keys(fields).length === 1) throw new DomainError("ARG");
  const origin = optionalText(fields, "from") || current.origin;
  const dest = optionalText(fields, "to") || current.dest;
  const mode = parseMode(fields, "mode", current.mode);
  const distance = parseIntField(fields, "distance", 0, MAX_DISTANCE, current.distance);
  const budget = parseIntField(fields, "budget", 0, MAX_BUDGET, current.budget);
  const priority = parseIntField(fields, "priority", 0, MAX_PRIORITY, current.priority);
  const candidate = buildRoute(rid, origin, dest, mode, distance, budget, priority);
  engine.journal.push(engine.registry);
  engine.registry.replace(candidate);
  return ["OK UPDATE " + describe(candidate)];
}

function applyRemove(engine, fields) {
  allowOnly(fields, ["id"]);
  const rid = parseId(fields, "id");
  engine.registry.get(rid);
  engine.journal.push(engine.registry);
  engine.registry.remove(rid);
  return ["OK REMOVE id=" + rid];
}

function applyRollback(engine, fields) {
  allowOnly(fields, ["steps"]);
  const steps = parseIntField(fields, "steps", 1, HISTORY_CAP, 1);
  const undone = engine.journal.restore(engine.registry, steps);
  return ["OK ROLLBACK steps=" + undone + " restored=" + engine.registry.size()];
}

module.exports = { createEngine, applyCreate, applyUpdate, applyRemove, applyRollback };
