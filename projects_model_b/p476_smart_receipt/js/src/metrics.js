"use strict";

const { CATEGORIES } = require("./lexer");
const { formatMoney } = require("./domain");

function computeStats(receipts) {
  const amounts = receipts.map((receipt) => receipt.amount).sort((a, b) => a - b);
  const count = amounts.length;
  const total = amounts.reduce((sum, value) => sum + value, 0);
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0 };
  }
  let median;
  if (count % 2 === 1) {
    median = amounts[Math.floor(count / 2)];
  } else {
    median = Math.floor((amounts[count / 2 - 1] + amounts[count / 2]) / 2);
  }
  const rank = Math.floor((90 * count + 99) / 100);
  const p90 = amounts[Math.max(0, rank - 1)];
  return {
    count, total, mean: Math.floor(total / count), median, p90,
  };
}

function evaluateMetrics(receipts) {
  const stats = computeStats(receipts);
  const lines = [
    "SUMMARY count=" + stats.count + " total=" + formatMoney(stats.total) +
      " mean=" + formatMoney(stats.mean) + " median=" + formatMoney(stats.median) +
      " p90=" + formatMoney(stats.p90),
  ];
  const groups = new Map();
  for (const category of CATEGORIES) {
    groups.set(category, { count: 0, total: 0 });
  }
  for (const receipt of receipts) {
    const group = groups.get(receipt.category);
    group.count += 1;
    group.total += receipt.amount;
  }
  for (const category of CATEGORIES) {
    const group = groups.get(category);
    if (group.count === 0) {
      continue;
    }
    const bps = stats.total === 0 ? 0 : Math.floor(group.total * 10000 / stats.total);
    lines.push("CATEGORY " + category + " count=" + group.count +
      " total=" + formatMoney(group.total) + " bps=" + bps);
  }
  return lines;
}

module.exports = { computeStats, evaluateMetrics };
