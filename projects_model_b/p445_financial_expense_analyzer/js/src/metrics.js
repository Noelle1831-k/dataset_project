"use strict";
// Integer statistical rollups and canonical report renderers.

const { budgetAlert } = require("./ops");
const {
  categoryExpenses,
  rankedExpenses,
  categoryRanks,
  topTotal,
} = require("./search");

function createMetrics(registry) {
  function summary() {
    const lines = [];
    let spentTotal = 0;
    let budgetTotal = 0;
    for (const name of registry.names()) {
      const view = budgetAlert(registry, name);
      spentTotal += view.spent;
      let budgetText = "none";
      if (view.limit !== null) {
        budgetTotal += view.limit;
        budgetText = String(view.limit);
      }
      lines.push(`CATEGORY ${name} spent=${view.spent} budget=${budgetText} `
        + `used_bps=${view.usedBps} status=${view.status}`);
    }
    const remaining = budgetTotal - spentTotal;
    lines.push(`TOTAL spent=${spentTotal} budget=${budgetTotal} remaining=${remaining} `
      + `entries=${registry.size()} categories=${registry.names().length}`);
    for (const name of registry.names()) {
      const view = budgetAlert(registry, name);
      if (view.status === "OVER") {
        lines.push(`ALERT ${name} over=${view.over}`);
        lines.push(`TIP ${name} trim=${view.over}`);
      }
    }
    const ranks = categoryRanks(registry);
    for (let index = 0; index < ranks.length; index += 1) {
      lines.push(`RANK ${index + 1} ${ranks[index].name} ${ranks[index].spent}`);
    }
    return lines;
  }

  function category(category) {
    const values = categoryExpenses(registry, category).map((expense) => expense.amount);
    values.sort((left, right) => left - right);
    let total = 0;
    for (const value of values) {
      total += value;
    }
    const count = values.length;
    const mean = count === 0 ? 0 : Math.floor(total / count);
    let median = 0;
    if (count > 0) {
      median = values[Math.floor(count / 2)];
      if (count % 2 === 0) {
        median = Math.floor((values[count / 2 - 1] + median) / 2);
      }
    }
    let p90 = 0;
    if (count > 0) {
      const index = Math.max(0, Math.floor((9 * count + 9) / 10) - 1);
      p90 = values[index];
    }
    const maximum = count === 0 ? 0 : values[count - 1];
    const lines = [`CATEGORY ${category} spent=${total} count=${count} mean=${mean} `
      + `median=${median} p90=${p90} max=${maximum}`];
    for (const expense of categoryExpenses(registry, category)) {
      lines.push(`EXPENSE ${expense.ident} ${expense.amount} ${expense.day} ${expense.category}`);
    }
    return lines;
  }

  return { summary, category };
}

function renderTop(registry, limit) {
  const selected = rankedExpenses(registry, limit);
  const lines = [];
  for (let index = 0; index < selected.length; index += 1) {
    const expense = selected[index];
    lines.push(`TOP ${index + 1} ${expense.ident} ${expense.amount} `
      + `${expense.category} ${expense.day}`);
  }
  lines.push(`TOPN total=${topTotal(selected)} count=${selected.length}`);
  return lines;
}

module.exports = { createMetrics, renderTop };
