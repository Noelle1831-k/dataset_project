"use strict";

// Stateful policy operations: registration, checkpointed updates, and replay.

const {
  ACTIVE, CATEGORIES, COMPLETE, canonicalStatus, copyQuest, createQuest, validateQuest,
} = require("./domain");
const { LexError, decodeNonNegative, splitTags, validToken } = require("./lexer");

const REGISTER_KEYS = new Set(["id", "name", "category", "difficulty", "objectives", "tags"]);
const UPDATE_KEYS = new Set(["id", "done", "status"]);
const ROLLBACK_KEYS = new Set(["id", "steps"]);

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function requireOnly(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new LexError("ARG");
    }
  }
}

function requireFields(fields, names) {
  for (const name of names) {
    if (!hasField(fields, name)) {
      throw new LexError("ARG");
    }
  }
}

function createOperations(registry, journal) {
  function register(fields) {
    requireOnly(fields, REGISTER_KEYS);
    requireFields(fields, ["id", "name", "category", "difficulty", "objectives"]);
    const questId = fields.id;
    if (!validToken(questId, 24)) {
      throw new LexError("ID");
    }
    if (!validToken(fields.name, 32, true)) {
      throw new LexError("ID");
    }
    const category = fields.category.toUpperCase();
    if (!CATEGORIES.includes(category)) {
      throw new LexError("ENUM");
    }
    const difficulty = decodeNonNegative(fields.difficulty);
    const objectives = decodeNonNegative(fields.objectives);
    if (difficulty < 1 || difficulty > 5 || objectives < 1 || objectives > 20) {
      throw new LexError("RANGE");
    }
    const tags = hasField(fields, "tags") ? splitTags(fields.tags) : [];
    if (registry.has(questId)) {
      throw new LexError("EXISTS");
    }
    const quest = createQuest(questId, fields.name, category, difficulty, objectives, 0, ACTIVE, tags);
    validateQuest(quest);
    registry.insert(quest);
    journal.record(quest);
    return quest;
  }

  function update(fields) {
    requireOnly(fields, UPDATE_KEYS);
    requireFields(fields, ["id"]);
    if (!hasField(fields, "done") && !hasField(fields, "status")) {
      throw new LexError("ARG");
    }
    const questId = fields.id;
    if (!validToken(questId, 24)) {
      throw new LexError("ID");
    }
    const current = registry.get(questId);
    if (current === undefined) {
      throw new LexError("NOT_FOUND");
    }
    let done = current.done;
    if (hasField(fields, "done")) {
      done = decodeNonNegative(fields.done);
      if (done < 0 || done > current.objectives) {
        throw new LexError("RANGE");
      }
    }
    let requested = null;
    if (hasField(fields, "status")) {
      requested = fields.status.toUpperCase();
      if (!["ACTIVE", "PAUSED", "COMPLETE"].includes(requested)) {
        throw new LexError("ENUM");
      }
    } else if (current.status !== COMPLETE) {
      requested = current.status;
    }
    const updated = copyQuest(current);
    updated.done = done;
    updated.status = canonicalStatus(done, current.objectives, requested);
    validateQuest(updated);
    registry.replace(updated);
    journal.record(updated);
    return updated;
  }

  function rollback(fields) {
    requireOnly(fields, ROLLBACK_KEYS);
    requireFields(fields, ["id", "steps"]);
    const questId = fields.id;
    if (!validToken(questId, 24)) {
      throw new LexError("ID");
    }
    const steps = decodeNonNegative(fields.steps);
    if (steps <= 0) {
      throw new LexError("RANGE");
    }
    if (registry.get(questId) === undefined) {
      throw new LexError("NOT_FOUND");
    }
    const restored = journal.rollback(questId, steps);
    registry.replace(restored);
    return { quest: restored, steps };
  }

  return { register, update, rollback };
}

module.exports = { createOperations, requireOnly, requireFields };
