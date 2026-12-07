"use strict";

const { efficiencyOf, spendOf, valueOf } = require("./domain");

function byId(left, right) {
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function filterItems(rows, cat, low, high) {
  const kept = [];
  for (const item of rows) {
    if (cat !== null && item.cat !== cat) {
      continue;
    }
    if (item.priority < low || item.priority > high) {
      continue;
    }
    kept.push(item);
  }
  kept.sort((left, right) => {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    return byId(left, right);
  });
  return kept;
}

function planCandidates(rows, budget) {
  const ranked = rows.slice().sort((left, right) => {
    const delta = efficiencyOf(right) - efficiencyOf(left);
    if (delta !== 0) {
      return delta;
    }
    if (valueOf(left) !== valueOf(right)) {
      return valueOf(right) - valueOf(left);
    }
    return byId(left, right);
  });
  const selected = [];
  let spend = 0;
  let value = 0;
  for (const item of ranked) {
    const cost = spendOf(item);
    if (spend + cost > budget) {
      continue;
    }
    selected.push(item);
    spend += cost;
    value += valueOf(item);
  }
  return { selected, spend, value };
}

function topValueIds(rows, limit) {
  const ranked = rows.slice().sort((left, right) => {
    if (valueOf(left) !== valueOf(right)) {
      return valueOf(right) - valueOf(left);
    }
    return byId(left, right);
  });
  return ranked.slice(0, limit).map((item) => item.id);
}

module.exports = { filterItems, planCandidates, topValueIds };
