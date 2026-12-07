"use strict";

const { tagCsv } = require("./parser");

function compareRows(left, right) {
  if (left.size !== right.size) {
    return left.size - right.size;
  }
  if (left.sid < right.sid) {
    return -1;
  }
  if (left.sid > right.sid) {
    return 1;
  }
  return 0;
}

function matches(item, lang, tag, low, high) {
  if (item.size < low || item.size > high) {
    return false;
  }
  if (lang !== "*" && item.lang !== lang) {
    return false;
  }
  if (tag !== "*" && !item.tags.includes(tag)) {
    return false;
  }
  return true;
}

function searchItems(store, lang, tag, low, high) {
  const found = [];
  for (const item of store.all()) {
    if (!matches(item, lang, tag, low, high)) {
      continue;
    }
    found.push(item);
  }
  found.sort(compareRows);
  return found;
}

function formatSearch(rows) {
  const lines = ["RESULT " + rows.length];
  for (const item of rows) {
    lines.push("SNIP " + item.sid + " " + item.lang + " " + item.size +
      " " + item.score + " " + item.uses + " " + tagCsv(item.tags));
  }
  return lines;
}

module.exports = { matches, searchItems, formatSearch, compareRows };
