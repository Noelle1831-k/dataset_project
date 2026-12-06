"use strict";

const parser = require("./parser");

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function gather(store, category) {
  const rows = [];
  for (const sid of store.ids()) {
    const source = store.get(sid);
    if (source === null) {
      continue;
    }
    if (category !== undefined && source.category !== category) {
      continue;
    }
    rows.push(source);
  }
  rows.sort((left, right) => compareId(left.id, right.id));
  return rows;
}

function listLines(store, category) {
  const rows = gather(store, category);
  if (rows.length === 0) {
    return ["NONE"];
  }
  const lines = [];
  for (const source of rows) {
    lines.push(`${source.id} ${source.category} ${source.total} ${source.target}`);
  }
  return lines;
}

function showLines(store, sid) {
  if (!parser.validId(sid)) {
    return ["ERR ID"];
  }
  const source = store.get(sid);
  if (source === null) {
    return ["ERR MISS"];
  }
  return [
    `SOURCE ${source.id}`,
    `CATEGORY ${source.category}`,
    `TOTAL ${source.total}`,
    `TARGET ${source.target}`,
    `BOOKINGS ${source.count}`,
  ];
}

function filterByCategory(store, category) {
  if (!parser.validCategory(category)) {
    return ["ERR CAT"];
  }
  return listLines(store, category);
}

module.exports = { compareId, gather, listLines, showLines, filterByCategory };
