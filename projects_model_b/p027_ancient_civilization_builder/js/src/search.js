"use strict";

const { outputTotal, structureValue } = require("./domain");

const SORT_KEYS = ["id", "level", "score", "output"];
const ORDERS = ["asc", "desc"];

function filterItems(items, type, minLevel) {
  const kept = [];
  for (const st of items) {
    if (type !== null && st.type !== type) {
      continue;
    }
    if (minLevel !== null && st.level < minLevel) {
      continue;
    }
    kept.push(st);
  }
  return kept;
}

function sortKeyValue(st, sortKey, era) {
  if (sortKey === "level") {
    return st.level;
  }
  if (sortKey === "score") {
    return structureValue(st);
  }
  if (sortKey === "output") {
    return outputTotal(st, era);
  }
  return st.id;
}

function sortItems(items, sortKey = "id", order = "asc", era = 1) {
  const rows = items.map((st) => ({ key: sortKeyValue(st, sortKey, era), id: st.id, st }));
  rows.sort((left, right) => {
    if (sortKey === "id") {
      if (left.key !== right.key) {
        const less = left.key < right.key;
        return order === "desc" ? (less ? 1 : -1) : less ? -1 : 1;
      }
    } else if (left.key !== right.key) {
      return order === "desc" ? right.key - left.key : left.key - right.key;
    }
    if (left.id === right.id) {
      return 0;
    }
    return left.id < right.id ? -1 : 1;
  });
  return rows.map((row) => row.st);
}

function takeTop(items, k) {
  if (k <= 0) {
    return items;
  }
  return items.slice(0, k);
}

function renderRow(st, era) {
  return (
    "ROW id=" + st.id +
    " type=" + st.type +
    " level=" + st.level +
    " output=" + outputTotal(st, era) +
    " value=" + structureValue(st)
  );
}

module.exports = { SORT_KEYS, ORDERS, filterItems, sortItems, takeTop, renderRow };
