"use strict";

const { classify, formatRow } = require("./domain");
const { LexError, parseArgs, parseCategory, parseUint } = require("./lexer");

const SORTS = ["id", "usage", "limit", "spent"];
const STATES = ["UNDER", "NEAR", "OVER"];

function parseFilter(tokens) {
  const args = parseArgs(tokens, ["cat", "status", "min_usage", "max_usage", "sort", "order", "top"]);
  const statusValue = args.status === undefined ? "" : args.status.toUpperCase();
  const options = {
    cat: args.cat === undefined ? null : parseCategory(args.cat),
    status: statusValue === "" ? null : statusValue,
    min: args.min_usage === undefined ? null : parseUint(args.min_usage, 1000000),
    max: args.max_usage === undefined ? null : parseUint(args.max_usage, 1000000),
    sort: args.sort === undefined ? "id" : args.sort,
    order: args.order === undefined ? "asc" : args.order,
    top: args.top === undefined ? null : parseUint(args.top, 1000),
  };
  if (options.status !== null && !STATES.includes(options.status)) {
    throw new LexError("ARG");
  }
  if (!SORTS.includes(options.sort) || !["asc", "desc"].includes(options.order)) {
    throw new LexError("ARG");
  }
  if (options.min !== null && options.max !== null && options.min > options.max) {
    throw new LexError("ARG");
  }
  if (options.top !== null && options.top <= 0) {
    throw new LexError("ARG");
  }
  return options;
}

function textCompare(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function sortRows(rows, sortKey, order) {
  if (sortKey === "id") {
    return rows.sort((left, right) => {
      const result = textCompare(left.id, right.id);
      return order === "desc" ? -result : result;
    });
  }
  const accessor = {
    usage: (budget) => (budget.spent * 10000) / budget.limit,
    limit: (budget) => budget.limit,
    spent: (budget) => budget.spent,
  }[sortKey];
  return rows.sort((left, right) => {
    const a = Math.floor(accessor(left));
    const b = Math.floor(accessor(right));
    if (a !== b) {
      return order === "desc" ? b - a : a - b;
    }
    return textCompare(left.id, right.id);
  });
}

function filterBudgets(repo, tokens) {
  const opts = parseFilter(tokens);
  const rows = [];
  for (const budget of repo.active()) {
    const { bp, state } = classify(budget);
    if (opts.cat !== null && budget.category !== opts.cat) {
      continue;
    }
    if (opts.status !== null && state !== opts.status) {
      continue;
    }
    if (opts.min !== null && bp < opts.min) {
      continue;
    }
    if (opts.max !== null && bp > opts.max) {
      continue;
    }
    rows.push(budget);
  }
  const matched = rows.length;
  sortRows(rows, opts.sort, opts.order);
  const page = opts.top === null ? rows : rows.slice(0, opts.top);
  const lines = [`OK FILTER count=${matched} shown=${page.length}`];
  for (const budget of page) {
    lines.push(formatRow(budget));
  }
  return { ok: true, lines };
}

module.exports = { parseFilter, sortRows, filterBudgets };
