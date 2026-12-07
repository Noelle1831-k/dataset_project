"use strict";

// Aggregate statistics and report formatting.

function buildReport(store, totals, rows) {
  let total = 0;
  for (const amount of totals.values()) {
    total += amount;
  }
  const categories = rows.length;
  let over = 0;
  for (const row of rows) {
    if (row.spend > row.budget) {
      over += 1;
    }
  }
  let avg = 0;
  if (categories > 0) {
    avg = Math.floor(total / categories);
  }
  return { total, categories, over, avg };
}

function basisPoints(part, whole) {
  if (whole <= 0 || part <= 0) {
    return 0;
  }
  return Math.floor((part * 10000) / whole);
}

function adviceCode(spend, budget) {
  if (budget <= 0) {
    if (spend > 0) {
      return "OVER";
    }
    return "OK";
  }
  if (spend > budget) {
    return "OVER";
  }
  if (spend * 10 >= budget * 9) {
    return "NEAR";
  }
  return "OK";
}

function tipRows(rows) {
  const out = [];
  for (const row of rows) {
    out.push({ name: row.name, code: adviceCode(row.spend, row.budget) });
  }
  return out;
}

function formatHeader(header) {
  return "REPORT " + header.total + " " + header.categories + " " +
    header.over + " " + header.avg;
}

function formatCat(row, total) {
  const pct = basisPoints(row.spend, total);
  return "CAT " + row.name + " " + row.spend + " " + row.budget + " " +
    row.delta + " " + pct;
}

function reduceRows(rows) {
  const acc = [];
  for (const row of rows) {
    acc.push({ name: row.name, spend: row.spend, budget: row.budget });
    if (acc.length >= 500) {
      break;
    }
  }
  return acc;
}

function summarize(rows) {
  const buckets = { OK: 0, NEAR: 0, OVER: 0 };
  for (const row of rows) {
    const code = adviceCode(row.spend, row.budget);
    buckets[code] += 1;
  }
  return buckets;
}

module.exports = {
  buildReport,
  basisPoints,
  adviceCode,
  tipRows,
  formatHeader,
  formatCat,
  reduceRows,
  summarize,
};
