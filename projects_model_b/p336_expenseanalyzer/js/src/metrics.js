"use strict";

const domain = require("./domain");
const search = require("./search");

function renderRecord(item) {
  return [`RECORD ${item.recordId} ${item.category} ${item.amount} ${item.essential}`];
}

function calculate(records, budget) {
  let total = 0;
  let essential = 0;
  let optional = 0;
  const amounts = [];
  for (const item of records) {
    total += item.amount;
    amounts.push(item.amount);
    if (item.essential === domain.ESSENTIAL) {
      essential += 1;
    } else {
      optional += 1;
    }
  }
  const count = records.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  amounts.sort((left, right) => left - right);
  let median = 0;
  if (count % 2 === 1) {
    median = amounts[Math.floor(count / 2)];
  } else if (count > 0) {
    median = Math.floor((amounts[count / 2 - 1] + amounts[count / 2]) / 2);
  }
  const over = budget > 0 && total > budget ? 1 : 0;
  return {
    count,
    total,
    mean,
    median,
    essential,
    optional,
    over,
    budget,
    status: domain.budgetStatus(total, budget),
  };
}

function renderReport(summary) {
  const line =
    `REPORT count=${summary.count} total=${summary.total} mean=${summary.mean} ` +
    `median=${summary.median} essential=${summary.essential} optional=${summary.optional} ` +
    `over=${summary.over} budget=${summary.budget} status=${summary.status}`;
  return [line];
}

function renderFilter(rows) {
  const lines = [`COUNT ${search.totalCount(rows)}`];
  for (const item of rows) {
    lines.push(`ITEM ${item.recordId} ${item.category} ${item.amount} ${item.essential}`);
  }
  lines.push("END");
  return lines;
}

function renderLeaderboard(rows) {
  const lines = [`COUNT ${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(`RANK ${index + 1} ${row.category} ${row.total} ${row.records}`);
  });
  lines.push("END");
  return lines;
}

module.exports = { renderRecord, calculate, renderReport, renderFilter, renderLeaderboard };
