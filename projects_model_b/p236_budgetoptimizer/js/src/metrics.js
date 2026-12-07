"use strict";

const { ADVICE_LIMIT, overspendOf, statusOf, utilBp } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const size = values.length;
  if (size % 2 === 1) {
    return values[(size - 1) / 2];
  }
  return Math.floor((values[size / 2 - 1] + values[size / 2]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * pct) / 100);
  return values[index];
}

function formatRow(category) {
  const util = utilBp(category.spent, category.budget);
  const status = statusOf(category.spent, category.budget);
  return `ROW name=${category.name} budget=${category.budget} spent=${category.spent} util=${util} status=${status} count=${category.count}`;
}

function rankLine(position, category, value) {
  const util = utilBp(category.spent, category.budget);
  return `RANK ${position} name=${category.name} value=${value} spent=${category.spent} budget=${category.budget} util=${util}`;
}

function compareNames(left, right) {
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function buildReport(engine) {
  const repo = engine.repo;
  const budgets = repo.budgets();
  const budgetTotal = repo.totalBudget();
  const spentTotal = repo.totalSpent();
  const header =
    `REPORT cats=${repo.count()} income=${engine.income} budget=${budgetTotal} spent=${spentTotal}` +
    ` remaining=${engine.income - spentTotal} util=${utilBp(spentTotal, budgetTotal)}` +
    ` median=${median(budgets)} p90=${percentile(budgets, 90)} over=${repo.overCount()}`;
  const lines = [header];
  const over = [];
  for (const item of repo.items.values()) {
    if (overspendOf(item.spent, item.budget) > 0) {
      over.push(item);
    }
  }
  over.sort((left, right) => {
    const delta = overspendOf(right.spent, right.budget) - overspendOf(left.spent, left.budget);
    if (delta !== 0) {
      return delta;
    }
    return compareNames(left, right);
  });
  for (const item of over.slice(0, ADVICE_LIMIT)) {
    const gap = overspendOf(item.spent, item.budget);
    lines.push(`ADVICE name=${item.name} overspend=${gap} cut=${gap}`);
  }
  return lines;
}

module.exports = { median, percentile, formatRow, rankLine, buildReport };
