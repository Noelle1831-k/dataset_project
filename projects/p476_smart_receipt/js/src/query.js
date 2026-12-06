"use strict";
// Filtering, range scans and record projection.
const { parseId, parseAmount, parseCategory, formatDate } = require("./parser");

function project(receipt) {
  return "REC " + receipt.rid + " " + formatDate(receipt.date) + " " +
    receipt.merchant + " " + receipt.amount + " " + receipt.category;
}

function inWindow(receipt, category, dateLo, dateHi, amountLo, amountHi) {
  if (category !== "*" && receipt.category !== category) {
    return false;
  }
  if (receipt.date < dateLo || receipt.date > dateHi) {
    return false;
  }
  if (receipt.amount < amountLo || receipt.amount > amountHi) {
    return false;
  }
  return true;
}

function scan(store, category, dateLo, dateHi, amountLo, amountHi) {
  const found = [];
  const items = store.allItems();
  for (let i = 0; i < items.length; i += 1) {
    const receipt = items[i];
    if (inWindow(receipt, category, dateLo, dateHi, amountLo, amountHi)) {
      found.push(receipt);
    }
  }
  return found;
}

function handleGet(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const rid = parseId(args[0]);
  if (rid === null) {
    return ["ERR ID"];
  }
  const receipt = store.get(rid);
  if (receipt === null) {
    return ["ERR NOTFOUND"];
  }
  return [project(receipt)];
}

function handleList(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const category = parseCategory(args[0], true);
  if (category === null) {
    return ["ERR NAME"];
  }
  const low = parseAmount(args[1], true);
  if (low === null) {
    return ["ERR AMOUNT"];
  }
  const high = parseAmount(args[2], true);
  if (high === null) {
    return ["ERR AMOUNT"];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const found = scan(store, category, 0, 99999999, low, high);
  found.sort(compareRanked);
  const lines = ["LIST " + found.length];
  for (let i = 0; i < found.length; i += 1) {
    lines.push(project(found[i]));
  }
  return lines;
}

function compareRanked(left, right) {
  if (left.amount !== right.amount) {
    return right.amount - left.amount;
  }
  if (left.rid < right.rid) {
    return -1;
  }
  return left.rid > right.rid ? 1 : 0;
}

module.exports = { project, inWindow, scan, handleGet, handleList, compareRanked };
