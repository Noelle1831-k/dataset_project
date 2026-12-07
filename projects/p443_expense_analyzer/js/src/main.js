"use strict";

// Command router plus stdin/stdout execution loop.
const fs = require("fs");

const parser = require("./parser");
const storeLib = require("./store");
const mutations = require("./mutations");
const historyLib = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleAdd(store, stack, toks) {
  if (toks.length !== 5) {
    return "ERR ARG_COUNT";
  }
  const id = parser.parseId(toks[1]);
  const amount = parser.parseAmount(toks[3]);
  const day = parser.parseDay(toks[4]);
  if (id === null || amount === null || day === null) {
    return "ERR BAD_ARG";
  }
  if (!parser.validCategory(toks[2])) {
    return "ERR BAD_CAT";
  }
  return mutations.addExpense(store, id, toks[2], amount, day, stack);
}

function handleUpdate(store, stack, toks) {
  if (toks.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const id = parser.parseId(toks[1]);
  const amount = parser.parseAmount(toks[2]);
  const day = parser.parseDay(toks[3]);
  if (id === null || amount === null || day === null) {
    return "ERR BAD_ARG";
  }
  return mutations.updateExpense(store, id, amount, day, stack);
}

function handleDel(store, stack, toks) {
  if (toks.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const id = parser.parseId(toks[1]);
  if (id === null) {
    return "ERR BAD_ARG";
  }
  return mutations.delExpense(store, id, stack);
}

function handleBudget(store, stack, toks) {
  if (toks.length !== 3) {
    return "ERR ARG_COUNT";
  }
  if (!parser.validCategory(toks[1])) {
    return "ERR BAD_CAT";
  }
  const cents = parser.parseBudget(toks[2]);
  if (cents === null) {
    return "ERR BAD_ARG";
  }
  return mutations.setCategoryBudget(store, toks[1], cents, stack);
}

function handleList(store) {
  const lines = [];
  const items = query.allItems(store);
  for (const item of items) {
    lines.push("ITEM " + item.id + " " + item.category + " " + item.amount + " " + item.day);
  }
  lines.push("TOTAL " + items.length + " " + query.totalAmount(store));
  return lines;
}

function handleRank(store, toks) {
  if (toks.length !== 2) {
    return ["ERR ARG_COUNT"];
  }
  const k = parser.parseRankK(toks[1]);
  if (k === null) {
    return ["ERR BAD_ARG"];
  }
  const totals = storeLib.categoryTotals(store);
  const rows = ranking.categoryRank(totals, store.budgets, k);
  const lines = [];
  for (const row of rows) {
    lines.push("RANK " + row.name + " " + row.spend + " " + row.budget + " " + row.delta);
  }
  return lines;
}

function handleReport(store) {
  const totals = storeLib.categoryTotals(store);
  const rows = query.categoryRows(store, totals);
  const ordered = ranking.sortRows(rows);
  const header = analytics.buildReport(store, totals, ordered);
  const lines = [analytics.formatHeader(header)];
  for (const row of ordered) {
    lines.push(analytics.formatCat(row, header.total));
  }
  for (const tip of analytics.tipRows(ordered)) {
    lines.push("TIP " + tip.name + " " + tip.code);
  }
  return lines;
}

function dispatch(store, stack, line) {
  const toks = parser.tokenize(line);
  if (toks.length === 0) {
    return [];
  }
  const cmd = toks[0].toUpperCase();
  if (cmd === "ADD") {
    return [handleAdd(store, stack, toks)];
  }
  if (cmd === "UPDATE") {
    return [handleUpdate(store, stack, toks)];
  }
  if (cmd === "DEL") {
    return [handleDel(store, stack, toks)];
  }
  if (cmd === "BUDGET") {
    return [handleBudget(store, stack, toks)];
  }
  if (cmd === "UNDO") {
    const count = historyLib.undoLast(stack, (act) => mutations.restoreAction(store, act));
    return ["OK UNDO " + count];
  }
  if (cmd === "LIST") {
    return handleList(store);
  }
  if (cmd === "RANK") {
    return handleRank(store, toks);
  }
  if (cmd === "REPORT") {
    return handleReport(store);
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  const store = storeLib.newStore();
  const stack = historyLib.newHistory();
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const upper = line.toUpperCase();
    if (upper === "QUIT" || upper === "EOF") {
      break;
    }
    const out = dispatch(store, stack, line);
    for (const item of out) {
      process.stdout.write(item + "\n");
    }
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  return run(text);
}

process.exitCode = main();
