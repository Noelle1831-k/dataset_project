"use strict";

const { createRegistry } = require("./registry");
const { JournalError, createJournal } = require("./journal");
const { classify, cloneBudget, createBudget } = require("./domain");
const {
  MAX_LIMIT,
  MAX_AMOUNT,
  parseArgs,
  parseCategory,
  parseId,
  parseUint,
  requireKeys,
} = require("./lexer");

function failed(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}

function createEngine(repo = createRegistry(), journal = createJournal()) {
  function create(tokens) {
    const args = requireKeys(parseArgs(tokens, ["id", "cat", "limit"]), ["id", "cat", "limit"]);
    const ident = parseId(args.id);
    const category = parseCategory(args.cat);
    const limit = parseUint(args.limit, MAX_LIMIT);
    if (limit <= 0) {
      return failed("ARG");
    }
    if (!repo.add(createBudget(ident, category, limit))) {
      return failed("EXISTS");
    }
    journal.record("CREATE", ident);
    const { bp, state } = classify(repo.get(ident));
    return { ok: true, lines: [`OK CREATE id=${ident} limit=${limit} usage_bp=${bp} status=${state}`] };
  }

  function spend(tokens) {
    const args = requireKeys(parseArgs(tokens, ["id", "amount"]), ["id", "amount"]);
    const ident = parseId(args.id);
    const amount = parseUint(args.amount, MAX_AMOUNT);
    if (amount <= 0) {
      return failed("ARG");
    }
    const budget = repo.get(ident);
    if (budget === null || !budget.active) {
      return failed("NOT_FOUND");
    }
    budget.spent += amount;
    journal.record("SPEND", ident, amount);
    const { bp, state } = classify(budget);
    return {
      ok: true,
      lines: [`OK SPEND id=${ident} spent=${budget.spent} usage_bp=${bp} status=${state}`],
    };
  }

  function update(tokens) {
    const args = requireKeys(parseArgs(tokens, ["id", "limit"]), ["id", "limit"]);
    const ident = parseId(args.id);
    const limit = parseUint(args.limit, MAX_LIMIT);
    if (limit <= 0) {
      return failed("ARG");
    }
    const budget = repo.get(ident);
    if (budget === null || !budget.active) {
      return failed("NOT_FOUND");
    }
    const oldLimit = budget.limit;
    budget.limit = limit;
    journal.record("UPDATE", ident, oldLimit);
    const { bp, state } = classify(budget);
    return {
      ok: true,
      lines: [`OK UPDATE id=${ident} limit=${limit} spent=${budget.spent} usage_bp=${bp} status=${state}`],
    };
  }

  function remove(tokens) {
    const args = requireKeys(parseArgs(tokens, ["id"]), ["id"]);
    const ident = parseId(args.id);
    const budget = repo.get(ident);
    if (budget === null || !budget.active) {
      return failed("NOT_FOUND");
    }
    const snapshot = cloneBudget(budget);
    repo.markRemoved(ident);
    journal.record("REMOVE", ident, 0, snapshot);
    return { ok: true, lines: [`OK REMOVE id=${ident} removed=${repo.removedCount()}`] };
  }

  function rollback(tokens) {
    const args = parseArgs(tokens, ["n"]);
    const count = parseUint(args.n === undefined ? "1" : args.n, 1000);
    try {
      const undone = journal.rollback(repo, count);
      return {
        ok: true,
        lines: [`OK ROLLBACK undone=${undone} journal=${journal.remaining()}`],
      };
    } catch (error) {
      if (error instanceof JournalError) {
        return failed(error.code);
      }
      throw error;
    }
  }

  return { repo, journal, create, spend, update, remove, rollback };
}

module.exports = { createEngine };
