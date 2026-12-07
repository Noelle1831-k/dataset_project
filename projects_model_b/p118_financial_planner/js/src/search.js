"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { DomainError, MAX_DAY } = domain;

/** Decode all / range:LO:HI / tail:N into a period descriptor. */
function parsePeriod(text) {
  if (text === "all") {
    return { mode: "all", lo: 0, hi: MAX_DAY, n: 0 };
  }
  if (text.startsWith("range:")) {
    const parts = text.split(":");
    if (parts.length !== 3) {
      throw new DomainError("BAD_ARG");
    }
    const low = lexer.decodeInt(parts[1], 0, MAX_DAY);
    const high = lexer.decodeInt(parts[2], 0, MAX_DAY);
    if (low > high) {
      throw new DomainError("BAD_ARG");
    }
    return { mode: "range", lo: low, hi: high, n: 0 };
  }
  if (text.startsWith("tail:")) {
    const count = lexer.decodeInt(text.slice(5), 1, MAX_DAY);
    return { mode: "tail", lo: 0, hi: MAX_DAY, n: count };
  }
  throw new DomainError("BAD_ARG");
}

/** Filter ledger entries by an inclusive day interval. */
function selectEntries(entries, spec) {
  let low;
  let high;
  if (spec.mode === "tail") {
    if (entries.size === 0) {
      return [];
    }
    let newest = 0;
    for (const entry of entries.values()) {
      if (entry.day > newest) {
        newest = entry.day;
      }
    }
    low = newest - spec.n + 1;
    if (low < 0) {
      low = 0;
    }
    high = newest;
  } else {
    low = spec.lo;
    high = spec.hi;
  }
  const selected = [];
  for (const entry of entries.values()) {
    if (entry.day >= low && entry.day <= high) {
      selected.push(entry);
    }
  }
  return selected;
}

/** Descending value, then ascending key. */
function ranked(a, b) {
  if (b.value !== a.value) {
    return b.value - a.value;
  }
  if (a.key < b.key) {
    return -1;
  }
  return a.key > b.key ? 1 : 0;
}

/** Expense totals per category as ranked rows. */
function spendRows(entries) {
  const totals = {};
  for (const entry of entries.values()) {
    if (entry.kind === "expense") {
      const seen = totals[entry.cat] === undefined ? 0 : totals[entry.cat];
      totals[entry.cat] = seen + entry.amt;
    }
  }
  const rows = Object.keys(totals).map((key) => ({ key, value: totals[key] }));
  rows.sort(ranked);
  return rows;
}

/** Budget utilisation basis points per configured category. */
function utilRows(registry) {
  const rows = [];
  for (const [category, budget] of registry.budgets.entries()) {
    const spend = registry.categorySpend(category);
    rows.push({ key: category, value: domain.utilBp(spend, budget.limit) });
  }
  rows.sort(ranked);
  return rows;
}

/** Goal funding totals as ranked rows. */
function fundedRows(registry) {
  const rows = [];
  for (const [goalId, goal] of registry.goals.entries()) {
    rows.push({ key: goalId, value: goal.funded });
  }
  rows.sort(ranked);
  return rows;
}

/** Keep at most `requested` ranked rows. */
function topK(rows, requested) {
  return rows.slice(0, domain.clampTop(requested, rows.length));
}

module.exports = { parsePeriod, selectEntries, spendRows, utilRows, fundedRows, topK };
