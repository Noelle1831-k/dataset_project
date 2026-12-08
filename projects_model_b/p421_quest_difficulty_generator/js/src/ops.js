"use strict";
// Stateful operations coordinating registry mutations and rollback history.
const { buildQuest, reviseQuest } = require("./domain");
const { createJournal } = require("./journal");
const { reject, intField, parseId, requireKeys } = require("./lexer");
const { createRegistry } = require("./registry");

const ATTRIBUTES = ["power", "skill", "time", "tier"];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function decodeAttributes(fields) {
    return {
      power: intField(fields, "power", 0, 999, undefined),
      skill: intField(fields, "skill", 0, 999, undefined),
      time: intField(fields, "time", 1, 240, undefined),
      tier: intField(fields, "tier", 1, 5, undefined),
    };
  }

  function register(fields) {
    requireKeys(fields, ["id", ...ATTRIBUTES]);
    if (!Object.hasOwn(fields, "id")) reject("SYNTAX");
    const qid = parseId(fields.id);
    const values = decodeAttributes(fields);
    const quest = buildQuest(
      qid,
      values.power === undefined ? 0 : values.power,
      values.skill === undefined ? 0 : values.skill,
      values.time === undefined ? 240 : values.time,
      values.tier === undefined ? 1 : values.tier,
    );
    if (!registry.add(quest)) reject("DUPLICATE");
    journal.recordAdd(qid);
    return {
      lines: [`OK REGISTER id=${qid} score=${quest.score} grade=${quest.grade} revision=${journal.revision()}`],
      stop: false,
    };
  }

  function update(fields) {
    requireKeys(fields, ["id", ...ATTRIBUTES]);
    if (!Object.hasOwn(fields, "id")) reject("SYNTAX");
    const qid = parseId(fields.id);
    const values = decodeAttributes(fields);
    if (ATTRIBUTES.every((key) => values[key] === undefined)) reject("BAD_ARG");
    const prior = registry.get(qid);
    if (prior === undefined) reject("NOT_FOUND");
    const quest = reviseQuest(prior, values.power, values.skill, values.time, values.tier);
    journal.recordModify(prior);
    registry.replace(quest);
    return {
      lines: [`OK UPDATE id=${qid} score=${quest.score} grade=${quest.grade} revision=${journal.revision()}`],
      stop: false,
    };
  }

  function remove(fields) {
    requireKeys(fields, ["id"]);
    if (!Object.hasOwn(fields, "id")) reject("SYNTAX");
    const qid = parseId(fields.id);
    const prior = registry.remove(qid);
    if (prior === undefined) reject("NOT_FOUND");
    journal.recordDelete(prior);
    return {
      lines: [`OK REMOVE id=${qid} remaining=${registry.count()} revision=${journal.revision()}`],
      stop: false,
    };
  }

  function rollback(fields) {
    requireKeys(fields, ["steps"]);
    const steps = intField(fields, "steps", 1, 10000, 1);
    const restored = journal.rollback(steps, registry);
    return {
      lines: [`OK ROLLBACK steps=${restored} revision=${journal.revision()} restored=${restored}`],
      stop: false,
    };
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createEngine };
