"use strict";

const query = require("./query");

function accuracyBp(item) {
  if (item.attempts === 0) {
    return 0;
  }
  return Math.floor(item.correct * 10000 / item.attempts);
}

function compareRank(left, right) {
  const leftAccuracy = accuracyBp(left);
  const rightAccuracy = accuracyBp(right);
  if (leftAccuracy !== rightAccuracy) {
    return rightAccuracy - leftAccuracy;
  }
  if (left.attempts !== right.attempts) {
    return right.attempts - left.attempts;
  }
  return left.id - right.id;
}

function ranked(store, low, high, limit) {
  const rows = query.matching(store, low, high);
  rows.sort(compareRank);
  if (limit > 0 && limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function leaderId(store, low, high) {
  const rows = query.matching(store, low, high);
  if (rows.length === 0) {
    return 0;
  }
  let best = rows[0];
  for (let index = 1; index < rows.length; index += 1) {
    if (compareRank(rows[index], best) < 0) {
      best = rows[index];
    }
  }
  return best.id;
}

module.exports = { accuracyBp, compareRank, ranked, leaderId };
