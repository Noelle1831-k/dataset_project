"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(record, needle) {
  if (record.title.toLowerCase().includes(needle)) {
    return true;
  }
  return record.category.toLowerCase().includes(needle);
}

function search(payload) {
  const keyword = parser.trim(payload);
  if (keyword.length === 0) {
    return ["ERR SYNTAX"];
  }
  const needle = keyword.toLowerCase();
  const found = [];
  for (const record of store.state.items) {
    if (matches(record, needle)) {
      found.push(record);
    }
  }
  found.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const lines = ["RESULTS " + found.length];
  for (const record of found) {
    let line = "S " + record.id;
    line += "|" + record.title;
    line += "|" + record.category;
    line += "|" + record.minutes;
    line += "|" + record.rating;
    lines.push(line);
  }
  return lines;
}

module.exports = { matches, search };
