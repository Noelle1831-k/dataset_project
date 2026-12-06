"use strict";

const fs = require("fs");
const { tokenizeLine, parsePosInt, validateArity, parseRangeBounds } = require("./parser");
const { LedgerStore } = require("./store");
const { setCategoryBudget, addExpenseEntry, deleteExpenseEntry } = require("./mutations");
const { revertLastAction } = require("./history");
const { listCategoryItems, queryAmountRange } = require("./query");
const { queryTopCategories } = require("./ranking");
const { computeSummaryLines, computeStatsLines } = require("./analytics");

function dispatchCommand(store, tokens) {
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    if (!validateArity(tokens, 1)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (cmd === "BUDGET") {
    const cents = validateArity(tokens, 3) ? parsePosInt(tokens[2]) : null;
    if (cents === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: setCategoryBudget(store, tokens[1], cents), stop: false };
  }
  if (cmd === "ADD") {
    const cents = validateArity(tokens, 4) ? parsePosInt(tokens[2]) : null;
    if (cents === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: addExpenseEntry(store, tokens[1], cents, tokens[3]), stop: false };
  }
  if (cmd === "DEL") {
    const eid = validateArity(tokens, 2) ? parsePosInt(tokens[1]) : null;
    if (eid === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: deleteExpenseEntry(store, eid), stop: false };
  }
  if (cmd === "UNDO") {
    if (!validateArity(tokens, 1)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: revertLastAction(store), stop: false };
  }
  if (cmd === "RANGE") {
    const bounds = validateArity(tokens, 3) ? parseRangeBounds(tokens[1], tokens[2]) : null;
    if (bounds === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: queryAmountRange(store, bounds.lo, bounds.hi), stop: false };
  }
  if (cmd === "STATS") {
    if (!validateArity(tokens, 1)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: computeStatsLines(store), stop: false };
  }
  if (cmd === "SUMMARY") {
    if (!validateArity(tokens, 1)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: computeSummaryLines(store), stop: false };
  }
  if (cmd === "TOP") {
    const k = validateArity(tokens, 2) ? parsePosInt(tokens[1]) : null;
    if (k === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: queryTopCategories(store, k), stop: false };
  }
  if (cmd === "LIST") {
    if (!validateArity(tokens, 2)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: listCategoryItems(store, tokens[1]), stop: false };
  }
  return { lines: ["ERR INVALID_CMD"], stop: false };
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  if (!raw) {
    return;
  }
  const store = new LedgerStore();
  const lines = raw.split(/\r?\n/);
  const out = [];
  for (let i = 0; i < lines.length; i++) {
    const tokens = tokenizeLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const res = dispatchCommand(store, tokens);
    for (let j = 0; j < res.lines.length; j++) {
      out.push(res.lines[j]);
    }
    if (res.stop) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
