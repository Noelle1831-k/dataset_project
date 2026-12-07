"use strict";

const {
  DAY_MIN,
  DAY_MAX,
  MAX_BUDGET,
  MAX_EXPENSE,
  MAX_INCOME,
  makeCategory,
  remainingOf,
  snapshotOf,
  statusOf,
} = require("./domain");
const { LexError, parseIntToken, parseName, splitOptions } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const search = require("./search");

const has = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function createEngine() {
  const engine = {
    repo: createRegistry(),
    journal: createJournal(),
    income: 0,
    incomeEntries: 0,
  };

  engine.dispatch = function dispatch(verb, args) {
    const handler = HANDLERS[verb];
    if (handler === undefined) {
      return ["ERR SYNTAX"];
    }
    try {
      return handler(engine, args);
    } catch (error) {
      const code = error instanceof LexError ? error.code : "UNKNOWN";
      return ["ERR " + code];
    }
  };
  return engine;
}

function applyCategory(engine, args) {
  if (args.length !== 2) {
    throw new LexError("SYNTAX");
  }
  const name = parseName(args[0]);
  const budget = parseIntToken(args[1], 0, MAX_BUDGET);
  if (engine.repo.items.has(name)) {
    throw new LexError("DUP");
  }
  engine.journal.record("CATEGORY", name, null, engine.income, engine.incomeEntries);
  engine.repo.add(makeCategory(name, budget));
  return [`OK CATEGORY name=${name} budget=${budget}`];
}

function applyExpense(engine, args) {
  if (args.length !== 3) {
    throw new LexError("SYNTAX");
  }
  const name = parseName(args[0]);
  const amount = parseIntToken(args[1], 1, MAX_EXPENSE);
  const day = parseIntToken(args[2], DAY_MIN, DAY_MAX);
  const category = engine.repo.require(name);
  engine.journal.record("EXPENSE", name, snapshotOf(category), engine.income, engine.incomeEntries);
  category.spent += amount;
  category.count += 1;
  const remaining = remainingOf(category.spent, category.budget);
  const status = statusOf(category.spent, category.budget);
  return [
    `OK EXPENSE name=${name} amount=${amount} day=${day} spent=${category.spent} remaining=${remaining} status=${status}`,
  ];
}

function applyIncome(engine, args) {
  if (args.length !== 1) {
    throw new LexError("SYNTAX");
  }
  const amount = parseIntToken(args[0], 1, MAX_INCOME);
  engine.journal.record("INCOME", "", null, engine.income, engine.incomeEntries);
  engine.income += amount;
  engine.incomeEntries += 1;
  return [`OK INCOME total=${engine.income} entries=${engine.incomeEntries}`];
}

function applyUpdate(engine, args) {
  if (args.length !== 2) {
    throw new LexError("SYNTAX");
  }
  const name = parseName(args[0]);
  const budget = parseIntToken(args[1], 0, MAX_BUDGET);
  const category = engine.repo.require(name);
  engine.journal.record("UPDATE", name, snapshotOf(category), engine.income, engine.incomeEntries);
  category.budget = budget;
  const status = statusOf(category.spent, category.budget);
  return [`OK UPDATE name=${name} budget=${budget} spent=${category.spent} status=${status}`];
}

function applyRemove(engine, args) {
  if (args.length !== 1) {
    throw new LexError("SYNTAX");
  }
  const name = parseName(args[0]);
  const category = engine.repo.require(name);
  engine.journal.record("REMOVE", name, snapshotOf(category), engine.income, engine.incomeEntries);
  engine.repo.drop(name);
  return [`OK REMOVE name=${name} cats=${engine.repo.count()}`];
}

function applyFilter(engine, args) {
  return search.runFilter(engine.repo, args);
}

function applyLeaderboard(engine, args) {
  return search.runLeaderboard(engine.repo, args);
}

function applyReport(engine, args) {
  if (args.length !== 0) {
    throw new LexError("ARG");
  }
  return metrics.buildReport(engine);
}

function applyRollback(engine, args) {
  const opts = splitOptions(args, ["steps"]);
  if (!has(opts, "steps")) {
    throw new LexError("ARG");
  }
  const steps = parseIntToken(opts.steps, 1, 10000);
  if (steps > engine.journal.size()) {
    throw new LexError("RANGE");
  }
  const restored = engine.journal.rollback(steps, engine.repo);
  engine.income = restored.income;
  engine.incomeEntries = restored.incomeEntries;
  return [`OK ROLLBACK steps=${steps} cats=${engine.repo.count()} income=${engine.income}`];
}

const HANDLERS = {
  CATEGORY: applyCategory,
  EXPENSE: applyExpense,
  INCOME: applyIncome,
  UPDATE: applyUpdate,
  REMOVE: applyRemove,
  FILTER: applyFilter,
  LEADERBOARD: applyLeaderboard,
  REPORT: applyReport,
  ROLLBACK: applyRollback,
};

module.exports = { createEngine };
