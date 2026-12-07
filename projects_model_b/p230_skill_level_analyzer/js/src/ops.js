"use strict";

// Mutation policy: journal first, then commit a validated domain change.
const domain = require("./domain");
const lexer = require("./lexer");

function createOperations(registry, journal) {
  function register(values) {
    const decoded = lexer.decodeSkill(values, true);
    if (decoded === null) return ["ERR ARG"];
    const { skill, attr, complexity, progression } = decoded;
    if (registry.exists(skill)) return ["ERR EXISTS"];
    const record = domain.makeSkill(skill, attr, complexity, progression);
    if (record === null) return ["ERR ARG"];
    journal.record(registry, "REGISTER");
    registry.add(record);
    const score = domain.scoreOf(record);
    return [`OK REGISTER ${skill} score=${score} status=${domain.statusFor(score)}`];
  }

  function update(values) {
    const decoded = lexer.decodeSkill(values, false);
    if (decoded === null) return ["ERR ARG"];
    const { skill, attr, complexity, progression } = decoded;
    const current = registry.get(skill);
    if (current === null) return ["ERR NOTFOUND"];
    const changed = domain.withChanges(current, attr, complexity, progression);
    const score = domain.scoreOf(changed);
    journal.record(registry, "UPDATE");
    registry.put(changed);
    return [`OK UPDATE ${skill} score=${score} status=${domain.statusFor(score)}`];
  }

  function remove(values) {
    if (!lexer.checkKeys(values, ["skill"]) || values.skill === undefined) {
      return ["ERR ARG"];
    }
    const skill = lexer.parseSlug(values.skill);
    if (skill === null) return ["ERR ARG"];
    if (!registry.exists(skill)) return ["ERR NOTFOUND"];
    journal.record(registry, "REMOVE");
    registry.remove(skill);
    return [`OK REMOVE ${skill} remaining=${registry.count()}`];
  }

  function rollback(values) {
    if (!lexer.checkKeys(values, ["steps"]) || values.steps === undefined) {
      return ["ERR ARG"];
    }
    const steps = lexer.parseIntStrict(values.steps, 1, 100);
    if (steps === null) return ["ERR ARG"];
    if (!journal.rollback(registry, steps)) return ["ERR NOHISTORY"];
    return [`OK ROLLBACK steps=${steps} skills=${registry.count()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
