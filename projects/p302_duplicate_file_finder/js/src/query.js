"use strict";

const ranking = require("./ranking");

function scanRange(store, minimum, maximum) {
  const selected = [];
  for (const item of store.all()) {
    if (item.size < minimum) {
      continue;
    }
    if (item.size > maximum) {
      continue;
    }
    selected.push(item);
  }
  return ranking.sortFiles(selected);
}

function formatList(store, minimum, maximum) {
  const selected = scanRange(store, minimum, maximum);
  let total = 0;
  for (const item of selected) {
    total += item.size;
  }
  const lines = ["FILES " + selected.length + " bytes=" + total];
  for (const item of selected) {
    lines.push(["FILE", item.id, item.name, item.size, item.hash, item.dir].join(" "));
  }
  return lines;
}

module.exports = { scanRange, formatList };
