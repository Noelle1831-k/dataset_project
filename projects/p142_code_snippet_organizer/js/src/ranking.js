"use strict";

function relevance(item) {
  return item.score * 100 + item.uses * 7 + item.tags.length * 3 -
    Math.floor(item.size / 10);
}

function compareRank(left, right) {
  const leftScore = relevance(left);
  const rightScore = relevance(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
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

function rankItems(store, tag, limit) {
  const rows = [];
  for (const item of store.all()) {
    if (tag !== "*" && !item.tags.includes(tag)) {
      continue;
    }
    rows.push(item);
  }
  rows.sort(compareRank);
  return rows.slice(0, limit);
}

function formatRank(rows) {
  const lines = ["RANK " + rows.length];
  let position = 1;
  for (const item of rows) {
    lines.push("POS " + position + " " + item.sid + " " +
      relevance(item) + " " + item.uses);
    position += 1;
  }
  return lines;
}

module.exports = { relevance, rankItems, formatRank, compareRank };
