"use strict";

const { TIERS } = require("./parser");
const { alertCount } = require("./query");

function totalSpend(store) {
  let total = 0;
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    total += store.get(ids[index]).spend;
  }
  return total;
}

function totalScore(store) {
  let total = 0;
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    total += store.get(ids[index]).score;
  }
  return total;
}

function medianScore(store) {
  const scores = [];
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    scores.push(store.get(ids[index]).score);
  }
  scores.sort(function (left, right) {
    return left - right;
  });
  if (scores.length === 0) {
    return 0;
  }
  return scores[Math.floor((scores.length - 1) / 2)];
}

function formatRow(vendor) {
  return vendor.id + " " + vendor.name + " " + vendor.tier + " " +
    vendor.score + " " + vendor.spend;
}

function formatRows(rows) {
  const lines = [];
  for (let index = 0; index < rows.length; index++) {
    lines.push(formatRow(rows[index]));
  }
  return lines;
}

function tierTotals(store) {
  const totals = [];
  for (let index = 0; index < TIERS.length; index++) {
    totals.push(store.tierCount(TIERS[index]));
  }
  return totals;
}

function reportLines(store) {
  const count = store.count();
  const spend = totalSpend(store);
  let average = 0;
  if (count > 0) {
    average = Math.floor(totalScore(store) / count);
  }
  const median = medianScore(store);
  const alerts = alertCount(store);
  const tiers = tierTotals(store);
  const lines = [];
  lines.push("REPORT " + count + " " + spend + " " + average + " " +
    median + " " + alerts);
  lines.push("TIERS " + tiers[0] + " " + tiers[1] + " " + tiers[2]);
  return lines;
}

module.exports = {
  totalSpend,
  totalScore,
  medianScore,
  formatRow,
  formatRows,
  tierTotals,
  reportLines,
};
