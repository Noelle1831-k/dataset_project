"use strict";
// Stateful mutations, policy rules and canonical OK lines.
const lexer = require("./lexer");
const domain = require("./domain");

function policyLines(category, spent, budget) {
  const util = domain.utilization(spent, budget);
  const lines = ["CATEGORY name=" + category + " spent=" + spent + " budget=" + budget +
    " util=" + util + " status=" + domain.statusFor(spent, budget)];
  const level = domain.alertLevel(util);
  if (level !== undefined) {
    lines.push("ALERT category=" + category + " level=" + level + " util=" + util);
  }
  return lines;
}

function createOperationEngine(registry, journal) {
  function register(tokens) {
    lexer.expectArity(tokens, 5);
    const rid = lexer.decodeInt(tokens[1], domain.ID_MIN, domain.ID_MAX, "BAD_ID");
    const category = lexer.decodeCategory(tokens[2]);
    const cents = lexer.decodeInt(tokens[3], 0, domain.AMOUNT_MAX, "BAD_AMOUNT");
    const day = lexer.decodeInt(tokens[4], domain.DAY_MIN, domain.DAY_MAX, "BAD_DAY");
    if (registry.has(rid)) throw new lexer.TokenError("DUP_ID");
    journal.push("REGISTER", registry.snapshot());
    if (!registry.insert(domain.createExpense(rid, category, cents, day))) {
      journal.pop();
      throw new lexer.TokenError("FULL");
    }
    return ["OK REGISTERED id=" + rid + " category=" + category + " cents=" + cents +
      " day=" + day + " count=" + registry.count()];
  }

  function update(tokens) {
    lexer.expectArity(tokens, 5);
    const rid = lexer.decodeInt(tokens[1], domain.ID_MIN, domain.ID_MAX, "BAD_ID");
    const category = lexer.decodeCategory(tokens[2]);
    const cents = lexer.decodeInt(tokens[3], 0, domain.AMOUNT_MAX, "BAD_AMOUNT");
    const day = lexer.decodeInt(tokens[4], domain.DAY_MIN, domain.DAY_MAX, "BAD_DAY");
    if (!registry.has(rid)) throw new lexer.TokenError("NOT_FOUND");
    journal.push("UPDATE", registry.snapshot());
    registry.replace(rid, domain.createExpense(rid, category, cents, day));
    return ["OK UPDATED id=" + rid + " category=" + category + " cents=" + cents +
      " day=" + day + " count=" + registry.count()];
  }

  function remove(tokens) {
    lexer.expectArity(tokens, 2);
    const rid = lexer.decodeInt(tokens[1], domain.ID_MIN, domain.ID_MAX, "BAD_ID");
    if (!registry.has(rid)) throw new lexer.TokenError("NOT_FOUND");
    journal.push("REMOVE", registry.snapshot());
    registry.remove(rid);
    return ["OK REMOVED id=" + rid + " count=" + registry.count()];
  }

  function budget(tokens) {
    lexer.expectArity(tokens, 3);
    const category = lexer.decodeCategory(tokens[1]);
    const cents = lexer.decodeInt(tokens[2], 0, domain.AMOUNT_MAX, "BAD_AMOUNT");
    journal.push("BUDGET", registry.snapshot());
    if (!registry.setBudget(category, cents)) {
      journal.pop();
      throw new lexer.TokenError("FULL");
    }
    return ["OK BUDGET category=" + category + " cents=" + cents];
  }

  function rollback(tokens) {
    lexer.expectArity(tokens, 2);
    const n = lexer.decodeInt(tokens[1], 1, domain.MAX_JOURNAL, "JOURNAL_RANGE");
    const state = journal.rollback(n);
    if (state === undefined) throw new lexer.TokenError("EMPTY");
    registry.restore(state);
    return ["OK ROLLBACK applied=" + n + " journal=" + journal.size()];
  }

  return { register, update, remove, budget, rollback };
}

module.exports = { createOperationEngine, policyLines };
