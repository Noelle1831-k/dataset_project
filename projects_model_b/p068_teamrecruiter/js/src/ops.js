"use strict";
const {
  MAX_AGE, MAX_BUDGET, MAX_FEE, MAX_JOURNAL_STEPS, MAX_RATING, MAX_SLOTS,
  MIN_AGE, MIN_RATING, normaliseRole, overallScore,
} = require("./domain");
const { decodeInt, hasOnlyKeys, identifierOk, rejectUnknown } = require("./lexer");

function createOperationEngine(registry, journal) {
  let budget = 0;
  let slots = 0;
  let initialized = false;

  function snapshot() {
    return { budget, players: registry.snapshotPlayers() };
  }

  function record() {
    journal.record(snapshot());
  }

  function init(pairs) {
    const error = hasOnlyKeys(pairs, ["budget", "slots"]);
    if (error) return [error];
    const budgetValue = decodeInt(pairs, "budget", 0, MAX_BUDGET);
    if (budgetValue.error) return [budgetValue.error];
    const slotValue = decodeInt(pairs, "slots", 1, MAX_SLOTS);
    if (slotValue.error) return [slotValue.error];
    budget = budgetValue.value;
    slots = slotValue.value;
    initialized = true;
    registry.clear();
    journal.reset(snapshot());
    return [`OK INIT budget=${budget} slots=${slots}`];
  }

  function sign(pairs) {
    if (!initialized) return ["ERR NO_INIT"];
    const unknown = rejectUnknown(pairs,
      ["id", "name", "role", "age", "skill", "potential", "fee"]);
    if (unknown) return [unknown];
    const required = ["id", "name", "role", "age", "skill", "potential", "fee"];
    if (required.some((key) => !(key in pairs))) return ["ERR MISSING_ARG"];
    const id = pairs.id;
    const name = pairs.name;
    if (!identifierOk(id) || !identifierOk(name)) return ["ERR SYNTAX"];
    const role = normaliseRole(pairs.role);
    if (role === null) return ["ERR ROLE"];
    const age = decodeInt(pairs, "age", MIN_AGE, MAX_AGE);
    if (age.error) return [age.error];
    const skill = decodeInt(pairs, "skill", MIN_RATING, MAX_RATING);
    if (skill.error) return [skill.error];
    const potential = decodeInt(pairs, "potential", MIN_RATING, MAX_RATING);
    if (potential.error) return [potential.error];
    const fee = decodeInt(pairs, "fee", 0, MAX_FEE);
    if (fee.error) return [fee.error];
    if (registry.get(id) !== undefined) return ["ERR DUP_ID"];
    if (registry.count() >= slots) return ["ERR ROSTER_FULL"];
    if (fee.value > budget) return ["ERR BUDGET"];
    const player = { id, name, role, age: age.value, skill: skill.value,
      potential: potential.value, fee: fee.value, score: 0 };
    player.score = overallScore(player);
    registry.add(player);
    budget -= fee.value;
    record();
    return [`OK SIGN id=${id} overall=${player.score} budget=${budget} roster=${registry.count()}`];
  }

  function train(pairs) {
    if (!initialized) return ["ERR NO_INIT"];
    const error = hasOnlyKeys(pairs, ["id", "gain"]);
    if (error) return [error];
    const player = registry.get(pairs.id);
    if (player === undefined) return ["ERR NOT_FOUND"];
    const gain = decodeInt(pairs, "gain", 1, 10);
    if (gain.error) return [gain.error];
    if (player.skill >= MAX_RATING) return ["ERR MAXED"];
    const effective = Math.min(gain.value, MAX_RATING - player.skill);
    const cost = effective * 250;
    if (cost > budget) return ["ERR BUDGET"];
    player.skill += effective;
    player.score = overallScore(player);
    budget -= cost;
    record();
    return [`OK TRAIN id=${player.id} skill=${player.skill} cost=${cost} budget=${budget}`];
  }

  function release(pairs) {
    if (!initialized) return ["ERR NO_INIT"];
    const error = hasOnlyKeys(pairs, ["id"]);
    if (error) return [error];
    const player = registry.remove(pairs.id);
    if (player === undefined) return ["ERR NOT_FOUND"];
    const refund = Math.floor(player.fee / 4);
    budget += refund;
    record();
    return [`OK RELEASE id=${player.id} refund=${refund} budget=${budget} roster=${registry.count()}`];
  }

  function rollback(pairs) {
    if (!initialized) return ["ERR NO_INIT"];
    const error = hasOnlyKeys(pairs, ["steps"]);
    if (error) return [error];
    const steps = decodeInt(pairs, "steps", 1, MAX_JOURNAL_STEPS);
    if (steps.error) return [steps.error];
    const restored = journal.rollback(steps.value);
    if (restored === null) return ["ERR ROLLBACK_RANGE"];
    budget = restored.budget;
    registry.restore(restored.players);
    return [`OK ROLLBACK steps=${steps.value} roster=${registry.count()} budget=${budget}`];
  }

  return {
    init, sign, train, release, rollback,
    snapshot,
    registry,
    isInitialized: () => initialized,
    getBudget: () => budget,
    getSlots: () => slots,
  };
}

module.exports = { createOperationEngine };
