"use strict";

const { isToken, parseIntStrict, inRange, lowerAscii } = require("./parser");
const { sortItems, topK } = require("./ranking");

const SORT_KEYS = ["id", "name", "value", "qty", "expires"];
const MAX_LIMIT = 1000;

function parseList(tokens) {
  if (tokens.length !== 4) {
    return null;
  }
  const cat = tokens[0];
  if (cat !== "ALL" && !isToken(cat)) {
    return null;
  }
  const sortKey = lowerAscii(tokens[1]);
  if (SORT_KEYS.indexOf(sortKey) < 0) {
    return null;
  }
  const limit = parseIntStrict(tokens[2]);
  if (!inRange(limit, 1, MAX_LIMIT)) {
    return null;
  }
  const substr = tokens[3];
  if (substr !== "-" && !isToken(substr)) {
    return null;
  }
  return { cat: cat, sort: sortKey, limit: limit, substr: substr };
}

function matchCategory(item, cat) {
  return cat === "ALL" ? true : item.cat === cat;
}

function matchName(item, substr) {
  if (substr === "-") {
    return true;
  }
  return lowerAscii(item.name).indexOf(lowerAscii(substr)) >= 0;
}

function filterItems(store, cat, substr) {
  const selected = [];
  const list = store.allItems();
  for (let i = 0; i < list.length; i += 1) {
    const item = list[i];
    if (!matchCategory(item, cat)) {
      continue;
    }
    if (!matchName(item, substr)) {
      continue;
    }
    selected.push(item);
  }
  return selected;
}

function formatRow(item) {
  return item.itemId + " " + item.name + " " + item.cat + " " + item.qty + " " +
    item.value + " " + item.total() + " " + item.expires + " " + item.status();
}

function runList(store, tokens) {
  const plan = parseList(tokens);
  if (plan === null) {
    return { err: "ARG", out: [] };
  }
  const selected = filterItems(store, plan.cat, plan.substr);
  const ordered = sortItems(selected, plan.sort);
  const shown = topK(ordered, plan.limit);
  const out = ["LIST " + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    out.push(formatRow(shown[i]));
  }
  return { err: null, out: out };
}

module.exports = { SORT_KEYS, MAX_LIMIT, parseList, matchCategory, matchName, filterItems, formatRow, runList };
