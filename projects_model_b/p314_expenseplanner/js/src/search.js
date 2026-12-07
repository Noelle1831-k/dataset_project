"use strict";

const domain = require("./domain");

function primaryValue(row, sortKey) {
  if (sortKey === "amount") {
    return row.amount;
  }
  if (sortKey === "day") {
    return row.day;
  }
  return row.ident;
}

function compareRows(left, right, sortKey, descending) {
  const leftValue = primaryValue(left, sortKey);
  const rightValue = primaryValue(right, sortKey);
  if (leftValue !== rightValue) {
    const delta = leftValue - rightValue;
    return descending ? -delta : delta;
  }
  return left.ident - right.ident;
}

function applyFilter(registry, period, options) {
  const category = options.category;
  const low = options.min;
  const high = options.max;
  const kept = [];
  for (const row of registry.periodRows(period)) {
    if (category !== undefined && row.category !== category) {
      continue;
    }
    if (low !== undefined && row.amount < low) {
      continue;
    }
    if (high !== undefined && row.amount > high) {
      continue;
    }
    kept.push(row);
  }
  if (kept.length === 0) {
    return ["NONE"];
  }
  const sortKey = options.sort || "id";
  const descending = (options.order || "asc") === "desc";
  kept.sort((left, right) => compareRows(left, right, sortKey, descending));
  const cap = options.limit;
  const bounded = cap === undefined ? kept : kept.slice(0, cap);
  return bounded.map((row) => domain.rowLine(row));
}

module.exports = { applyFilter, compareRows, primaryValue };
