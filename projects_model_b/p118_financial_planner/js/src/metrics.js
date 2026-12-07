"use strict";

const domain = require("./domain");

/** Floor median of a non-negative integer list. */
function median(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  if (count % 2 === 1) {
    return ordered[(count - 1) / 2];
  }
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

/** Nearest-rank 90th percentile using a floored index. */
function percentile90(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((count - 1) * 90) / 100);
  return ordered[index];
}

/** Integer-only report summary for a selected entry set. */
function summarize(entries, label) {
  let income = 0;
  let expense = 0;
  const expenses = [];
  for (const entry of entries) {
    if (entry.kind === "income") {
      income += entry.amt;
    } else {
      expense += entry.amt;
      expenses.push(entry.amt);
    }
  }
  const net = income - expense;
  const average = expenses.length > 0 ? Math.floor(expense / expenses.length) : 0;
  return {
    label,
    count: entries.length,
    income,
    expense,
    net,
    savingsBp: domain.signedBp(net, income),
    avg: average,
    median: median(expenses),
    p90: percentile90(expenses),
  };
}

/** Render the canonical REPORT record. */
function formatReport(summary) {
  return (
    `REPORT period=${summary.label} entries=${summary.count} ` +
    `income=${summary.income} expense=${summary.expense} net=${summary.net} ` +
    `savings_bp=${summary.savingsBp} avg_expense=${summary.avg} ` +
    `median_expense=${summary.median} p90_expense=${summary.p90}`
  );
}

/** Render a LEADERBOARD header plus ranked rows. */
function formatLeaderboard(metric, rows, unit) {
  const lines = [`LEADERBOARD metric=${metric} count=${rows.length}`];
  let rank = 1;
  for (const row of rows) {
    lines.push(`${rank}. ${row.key} ${row.value} ${unit}`);
    rank += 1;
  }
  return lines;
}

module.exports = { median, percentile90, summarize, formatReport, formatLeaderboard };
