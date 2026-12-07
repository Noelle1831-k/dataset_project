"use strict";

const { LexError } = require("./lexer");
const {
  buildUser, validateBudget, validateRollback, validateSpend,
} = require("./domain");

function envelopeState(spent, limit) {
  if (spent > limit) return "OVER";
  if (limit > 0 && spent * 10000 >= limit * 9000) return "WARN";
  return "OK";
}

function createEngine(registry, journal) {
  function register(pairs) {
    const user = buildUser(pairs);
    registry.add(user);
    return `OK REGISTER id=${user.id} name=${user.name}`;
  }

  function budget(pairs) {
    const [uid, cat, limit] = validateBudget(pairs);
    const user = registry.get(uid);
    journal.push(uid, registry.snapshot(uid));
    user.budgets.set(cat, limit);
    return `OK BUDGET id=${uid} category=${cat} limit=${limit}`;
  }

  function spend(pairs) {
    const [uid, cat, amount] = validateSpend(pairs);
    const user = registry.get(uid);
    if (!user.budgets.has(cat)) throw new LexError("NO_BUDGET");
    journal.push(uid, registry.snapshot(uid));
    const spent = (user.spends.get(cat) || 0) + amount;
    user.spends.set(cat, spent);
    const limit = user.budgets.get(cat);
    return `OK SPEND id=${uid} category=${cat} spent=${spent} ` +
      `limit=${limit} state=${envelopeState(spent, limit)}`;
  }

  function rollback(pairs) {
    const [uid, steps] = validateRollback(pairs);
    registry.get(uid);
    if (journal.depth(uid) === 0) throw new LexError("EMPTY");
    const result = journal.rollback(uid, steps);
    registry.restore(uid, result.snapshot);
    const total = registry.totalSpent(result.snapshot);
    return `OK ROLLBACK id=${uid} steps=${steps} spent=${total} ` +
      `remaining=${result.remaining}`;
  }

  return { registry, journal, register, budget, spend, rollback };
}

module.exports = { createEngine, envelopeState };
