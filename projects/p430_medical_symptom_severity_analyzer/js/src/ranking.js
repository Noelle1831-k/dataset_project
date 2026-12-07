"use strict";

function compareRank(left, right) {
  if (left.severity !== right.severity) {
    return right.severity - left.severity;
  }
  if (left.duration !== right.duration) {
    return right.duration - left.duration;
  }
  if (left.day !== right.day) {
    return left.day - right.day;
  }
  return left.id - right.id;
}

function rankAll(store, sym) {
  const rows = store.matching(sym);
  rows.sort(compareRank);
  return rows;
}

function topK(rows, limit) {
  const target = limit < rows.length ? limit : rows.length;
  const selected = [];
  let index = 0;
  while (index < target) {
    selected.push(rows[index]);
    index += 1;
  }
  return selected;
}

function rankRecords(store, limit, sym) {
  return topK(rankAll(store, sym), limit);
}

module.exports = { compareRank, rankAll, topK, rankRecords };
