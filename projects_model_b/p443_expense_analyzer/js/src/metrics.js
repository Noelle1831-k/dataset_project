"use strict";

const { STATUS } = require("./domain");

function formatReport(rows) {
  const lines = [];
  for (const row of rows) {
    lines.push(
      "REPORT category=" + row.category + " spend=" + row.spend +
      " limit=" + row.limit + " remaining=" + row.remaining +
      " status=" + row.status
    );
  }
  return lines;
}

function summaryLine(rows) {
  let over = 0;
  let under = 0;
  let exact = 0;
  let unbudgeted = 0;
  let totalSpend = 0;
  let totalLimit = 0;
  for (const row of rows) {
    totalSpend += row.spend;
    if (row.limit >= 0) {
      totalLimit += row.limit;
    }
    if (row.status === STATUS.OVER) {
      over += 1;
    } else if (row.status === STATUS.UNDER) {
      under += 1;
    } else if (row.status === STATUS.EXACT) {
      exact += 1;
    } else {
      unbudgeted += 1;
    }
  }
  return "SUMMARY categories=" + rows.length + " total_spend=" + totalSpend +
    " total_limit=" + totalLimit + " over=" + over + " under=" + under +
    " exact=" + exact + " unbudgeted=" + unbudgeted;
}

function median(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function p90(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const rank = Math.floor((90 * size + 99) / 100) - 1;
  return values[rank];
}

function statsLine(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = values.length > 0 ? Math.floor(total / values.length) : 0;
  return "STATS count=" + values.length + " mean=" + mean +
    " median=" + median(values) + " p90=" + p90(values);
}

function formatLeaderboard(selected, overallTotal) {
  const lines = [];
  let total = 0;
  let position = 1;
  for (const expense of selected) {
    total += expense.amount;
    lines.push(
      "RANK pos=" + position + " id=" + expense.ident +
      " category=" + expense.category + " amount=" + expense.amount
    );
    position += 1;
  }
  const shareBp = overallTotal > 0 ? Math.floor((total * 10000) / overallTotal) : 0;
  lines.push(
    "LEADERBOARD count=" + selected.length + " amount=" + total +
    " share_bp=" + shareBp
  );
  return lines;
}

module.exports = { formatReport, summaryLine, statsLine, formatLeaderboard };
