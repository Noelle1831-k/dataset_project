"use strict";

const parser = require("./parser");

function search(store, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const [fieldText, minText, maxText] = args;
  let only = -1;
  if (fieldText !== "ALL") {
    only = parser.fieldIndex(fieldText);
    if (only < 0) {
      return ["ERR FIELD"];
    }
  }
  const minimum = parser.parseBounded(minText, 0, 100);
  const maximum = parser.parseBounded(maxText, 0, 100000);
  if (minimum === null || maximum === null) {
    return ["ERR RANGE"];
  }
  const matched = [];
  for (const item of store.items.values()) {
    if (only >= 0 && item.field !== only) {
      continue;
    }
    if (item.quality < minimum || item.cost > maximum) {
      continue;
    }
    matched.push(item);
  }
  matched.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  const lines = ["QUERY " + matched.length];
  for (const item of matched) {
    lines.push("ITEM " + item.id + " " + parser.fieldName(item.field) + " " +
      item.quality + " " + item.cost + " " + item.runs + " " + item.last);
  }
  lines.push("END");
  return lines;
}

module.exports = { search };
