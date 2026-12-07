"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { DomainError, MAX_CENTS, MAX_DAY, STATUS_MET } = domain;

/** Factory for the stateful mutation engine. */
function createEngine(registry, journal) {
  const handlers = {
    ACCOUNT: doAccount,
    BUDGET: doBudget,
    ENTRY: doEntry,
    GOAL: doGoal,
    FUND: doFund,
    REMOVE: doRemove,
    ROLLBACK: doRollback,
  };

  function apply(command, tokens) {
    const handler = handlers[command];
    if (handler === undefined) {
      throw new DomainError("BAD_SYNTAX");
    }
    return handler(tokens);
  }

  function doAccount(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["id", "name", "type", "open"]),
      ["id", "name", "type"]
    );
    const accountId = lexer.decodeName(pairs.id);
    const name = lexer.decodeName(pairs.name);
    const kind = lexer.decodeChoice(pairs.type, domain.ACCOUNT_TYPES);
    const opened = "open" in pairs ? lexer.decodeInt(pairs.open, 0, MAX_DAY) : 0;
    if (registry.accounts.has(accountId)) {
      throw new DomainError("DUPLICATE");
    }
    journal.record("accounts", accountId, null);
    registry.addAccount(domain.makeAccount(accountId, name, kind, opened));
    return [`OK ACCOUNT id=${accountId} name=${name} type=${kind}`];
  }

  function doBudget(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["cat", "limit"]),
      ["cat", "limit"]
    );
    const category = lexer.decodeName(pairs.cat);
    const limit = lexer.decodeInt(pairs.limit, 1, MAX_CENTS);
    const previous = registry.lookup("budgets", category);
    journal.record("budgets", category, previous);
    registry.putBudget(domain.makeBudget(category, limit));
    return [`OK BUDGET cat=${category} limit=${limit}`];
  }

  function doEntry(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["id", "acct", "kind", "cat", "amt", "day"]),
      ["id", "acct", "kind", "cat", "amt", "day"]
    );
    const entryId = lexer.decodeName(pairs.id);
    const accountId = lexer.decodeName(pairs.acct);
    const kind = lexer.decodeChoice(pairs.kind, domain.ENTRY_KINDS);
    const category = lexer.decodeName(pairs.cat);
    const amount = lexer.decodeInt(pairs.amt, 1, MAX_CENTS);
    const day = lexer.decodeInt(pairs.day, 0, MAX_DAY);
    if (registry.entries.has(entryId)) {
      throw new DomainError("DUPLICATE");
    }
    registry.account(accountId);
    journal.record("entries", entryId, null);
    registry.addEntry(
      domain.makeEntry(entryId, accountId, kind, category, amount, day)
    );
    const lines = [
      `OK ENTRY id=${entryId} kind=${kind} amt=${amount} cat=${category} day=${day}`,
    ];
    if (kind === "expense") {
      lines.push(...checkBudget(category));
    }
    return lines;
  }

  function checkBudget(category) {
    const budget = registry.lookup("budgets", category);
    if (budget === null) {
      return [];
    }
    const spend = registry.categorySpend(category);
    if (spend <= budget.limit) {
      return [];
    }
    const util = domain.utilBp(spend, budget.limit);
    return [
      `ALERT BUDGET_EXCEEDED cat=${category} spend=${spend} limit=${budget.limit} util_bp=${util}`,
    ];
  }

  function doGoal(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["id", "name", "target", "by"]),
      ["id", "name", "target", "by"]
    );
    const goalId = lexer.decodeName(pairs.id);
    const name = lexer.decodeName(pairs.name);
    const target = lexer.decodeInt(pairs.target, 1, MAX_CENTS);
    const deadline = lexer.decodeInt(pairs.by, 0, MAX_DAY);
    if (registry.goals.has(goalId)) {
      throw new DomainError("DUPLICATE");
    }
    journal.record("goals", goalId, null);
    registry.addGoal(domain.makeGoal(goalId, name, target, deadline));
    return [`OK GOAL id=${goalId} target=${target} by=${deadline}`];
  }

  function doFund(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["goal", "amt"]),
      ["goal", "amt"]
    );
    const goalId = lexer.decodeName(pairs.goal);
    const amount = lexer.decodeInt(pairs.amt, 1, MAX_CENTS);
    const goal = registry.goal(goalId);
    const wasMet = domain.goalStatus(goal) === STATUS_MET;
    journal.record("goals", goalId, goal);
    goal.funded += amount;
    const progress = domain.utilBp(goal.funded, goal.target);
    const lines = [
      `OK FUND goal=${goalId} amt=${amount} funded=${goal.funded} progress_bp=${progress}`,
    ];
    if (!wasMet && domain.goalStatus(goal) === STATUS_MET) {
      lines.push(
        `ALERT GOAL_MET id=${goalId} funded=${goal.funded} target=${goal.target}`
      );
    }
    return lines;
  }

  function doRemove(tokens) {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["id", "kind"]),
      ["id", "kind"]
    );
    const entityId = lexer.decodeName(pairs.id);
    const kind = lexer.decodeChoice(pairs.kind, ["account", "entry", "goal"]);
    const collection = { account: "accounts", entry: "entries", goal: "goals" }[kind];
    const previous = registry.lookup(collection, entityId);
    if (previous === null) {
      throw new DomainError("NOT_FOUND");
    }
    journal.record(collection, entityId, previous);
    registry.drop(collection, entityId);
    return [`OK REMOVE kind=${kind} id=${entityId}`];
  }

  function doRollback(tokens) {
    const pairs = lexer.requireKeys(lexer.parsePairs(tokens, ["n"]), ["n"]);
    const requested = lexer.decodeInt(pairs.n, 1, 1000000000);
    if (journal.depth() === 0) {
      throw new DomainError("EMPTY");
    }
    const undone = journal.rollback(requested);
    return [
      `ROLLBACK undone=${undone} requested=${requested} journal=${journal.depth()}`,
    ];
  }

  return { apply, registry, journal, handlers };
}

module.exports = { createEngine };
