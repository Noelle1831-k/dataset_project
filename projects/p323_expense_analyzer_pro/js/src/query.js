"use strict";

// Filtering, range scans and listing for the expense ledger.

const { parseAmount, parseCategory } = require("./parser");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function sortedItems(store) {
  const pairs = [];
  for (const entry of store.items.entries()) {
    pairs.push({ id: entry[0], record: entry[1] });
  }
  pairs.sort((left, right) => {
    if (left.record.date !== right.record.date) {
      return left.record.date - right.record.date;
    }
    return compareIds(left.id, right.id);
  });
  return pairs;
}

function filterItems(store, category, low, high) {
  const selected = [];
  for (const pair of sortedItems(store)) {
    if (category !== null && pair.record.cat !== category) {
      continue;
    }
    if (pair.record.amount < low || pair.record.amount > high) {
      continue;
    }
    selected.push(pair);
  }
  return selected;
}

function cmdList(store, args) {
  let category = null;
  let low = 0;
  let high = 1000000000;
  if (args.length === 1) {
    category = parseCategory(args[0]);
    if (category === null) {
      return ["ERR CAT"];
    }
  } else if (args.length === 3) {
    category = parseCategory(args[0]);
    if (category === null) {
      return ["ERR CAT"];
    }
    low = parseAmount(args[1]);
    if (low === null) {
      return ["ERR AMOUNT"];
    }
    high = parseAmount(args[2]);
    if (high === null) {
      return ["ERR AMOUNT"];
    }
    if (low > high) {
      return ["ERR RANGE"];
    }
  } else if (args.length !== 0) {
    return ["ERR ARG_COUNT"];
  }
  const picked = filterItems(store, category, low, high);
  const lines = ["LIST " + String(picked.length)];
  for (const pair of picked) {
    lines.push("E " + pair.id + " " + pair.record.cat + " " +
      String(pair.record.amount) + " " + String(pair.record.date));
  }
  return lines;
}

function spendByCategory(store) {
  const totals = new Map();
  for (const record of store.items.values()) {
    if (totals.has(record.cat)) {
      totals.set(record.cat, totals.get(record.cat) + record.amount);
    } else {
      totals.set(record.cat, record.amount);
    }
  }
  return totals;
}

module.exports = { sortedItems, filterItems, cmdList, spendByCategory };
