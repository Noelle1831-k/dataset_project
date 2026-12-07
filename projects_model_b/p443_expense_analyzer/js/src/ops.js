"use strict";

const { buildBudget, buildExpense, overrun, STATUS } = require("./domain");
const { createJournal } = require("./journal");
const { formatLeaderboard, formatReport, statsLine, summaryLine } = require("./metrics");
const { createRepository } = require("./registry");
const { buildRows, collectLeaderboard, deriveAmounts } = require("./search");

function createOperationEngine() {
  const repository = createRepository();
  const journal = createJournal();

  function alertLines(category) {
    const excess = overrun(repository.spendFor(category), repository.budgetLimit(category));
    return excess > 0 ? ["ALERT category=" + category + " over=" + excess] : [];
  }

  function register(ident, category, amount) {
    if (repository.hasExpense(ident)) {
      return ["ERR EXISTS"];
    }
    repository.addExpense(buildExpense(ident, category, amount));
    journal.recordRegister(ident);
    const lines = ["OK REGISTER id=" + ident + " count=" + repository.count()];
    return lines.concat(alertLines(category));
  }

  function update(ident, category, amount) {
    const previous = repository.getExpense(ident);
    if (previous === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.recordUpdate(previous);
    repository.replaceExpense(buildExpense(ident, category, amount));
    const lines = ["OK UPDATE id=" + ident + " count=" + repository.count()];
    return lines.concat(alertLines(category));
  }

  function remove(ident) {
    const previous = repository.getExpense(ident);
    if (previous === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.recordRemove(previous);
    repository.deleteExpense(ident);
    return ["OK REMOVE id=" + ident + " count=" + repository.count()];
  }

  function budget(category, limit) {
    const oldLimit = repository.budgetLimit(category);
    journal.recordBudget(category, oldLimit);
    repository.setBudget(category, limit);
    const lines = ["OK BUDGET category=" + category + " limit=" + limit];
    return lines.concat(alertLines(category));
  }

  function rollback(steps) {
    const actual = journal.rewind(repository, steps);
    return ["OK ROLLBACK steps=" + actual + " count=" + repository.count()];
  }

  function report(category) {
    if (category !== undefined && !repository.categoryNames().includes(category)) {
      return ["ERR NOT_FOUND"];
    }
    const rows = buildRows(repository, category);
    const amounts = deriveAmounts(repository, category);
    return formatReport(rows).concat([summaryLine(rows), statsLine(amounts)]);
  }

  function leaderboard(width, category) {
    const selected = collectLeaderboard(repository, width, category);
    return formatLeaderboard(selected, repository.totalSpend());
  }

  return { repository, journal, register, update, remove, budget, rollback, report, leaderboard };
}

module.exports = { createOperationEngine, STATUS };
