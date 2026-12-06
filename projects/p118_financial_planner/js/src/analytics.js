"use strict";
const ranking = require("./ranking");

function report(state) {
  let income = 0;
  let expense = 0;
  let expenseCount = 0;
  for (const txn of state.txns) {
    if (txn.kind === "IN") {
      income += txn.amount;
    } else {
      expense += txn.amount;
      expenseCount += 1;
    }
  }
  const average = expenseCount > 0 ? Math.floor(expense / expenseCount) : 0;
  const lines = [
    `REPORT TXNS=${state.txns.length} INCOME=${income} EXPENSE=${expense} ` +
    `NET=${income - expense} AVG_EXP=${average}`
  ];
  const spends = ranking.spentByCategory(state);
  const budgets = state.budgets.slice().sort((left, right) =>
    left.cat < right.cat ? -1 : left.cat > right.cat ? 1 : 0);
  let totalLimit = 0;
  let overCount = 0;
  for (const budget of budgets) {
    totalLimit += budget.limit;
    if (ranking.budgetStatus(spends[budget.cat] || 0, budget.limit) === "OVER") {
      overCount += 1;
    }
  }
  lines.push(`BUDGETS ${budgets.length} ${totalLimit} ${overCount}`);
  const top = ranking.topCategories(state, 3);
  for (let i = 0; i < top.length; i++) {
    const category = top[i][0];
    const spent = top[i][1];
    const found = state.findBudget(category);
    const limit = found === undefined ? 0 : found.limit;
    lines.push(`TOP ${i + 1} ${category} ${spent} ${limit} ` +
      `${ranking.basisPoints(spent, limit)} ${ranking.budgetStatus(spent, limit)}`);
  }
  for (const budget of budgets) {
    const spent = spends[budget.cat] || 0;
    lines.push(`BUDGET ${budget.cat} ${budget.limit} ${spent} ` +
      `${ranking.basisPoints(spent, budget.limit)} ` +
      `${ranking.budgetStatus(spent, budget.limit)}`);
  }
  return lines.join("\n");
}

module.exports = { report };
