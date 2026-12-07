"use strict";

const { ROLE_BONUS } = require("./parser");

function classScore(item) {
  const bonus = ROLE_BONUS[item.role] ? ROLE_BONUS[item.role] : 0;
  return item.atk * 3 + item.dfn * 2 + item.util * 4 + bonus;
}

function sortedClasses(store) {
  const items = store.classes.slice();
  items.sort((left, right) => {
    const delta = classScore(right) - classScore(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.cid < right.cid) {
      return -1;
    }
    if (left.cid > right.cid) {
      return 1;
    }
    return 0;
  });
  return items;
}

function rank(store, k) {
  const items = sortedClasses(store);
  let limit = k;
  if (limit > items.length) {
    limit = items.length;
  }
  const lines = [`RANK k=${k} count=${limit}`];
  let position = 1;
  for (const item of items.slice(0, limit)) {
    lines.push(`POS ${position} ${item.cid} ${classScore(item)}`);
    position += 1;
  }
  return lines;
}

module.exports = { classScore, sortedClasses, rank };
