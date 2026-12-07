"use strict";

const { reverseReach, idsOfKind } = require("./query");

function impactScores(store, kind) {
  const ids = kind === null ? store.allIds() : idsOfKind(store, kind);
  const scores = [];
  for (const nid of ids) {
    const reachable = reverseReach(store, nid);
    scores.push([nid, reachable.length]);
  }
  return scores;
}

function compareRank(left, right) {
  if (left[1] !== right[1]) {
    return right[1] - left[1];
  }
  return left[0] - right[0];
}

function rank(store, k, kind) {
  const scores = impactScores(store, kind);
  scores.sort(compareRank);
  const selected = [];
  let index = 0;
  while (index < scores.length && index < k) {
    selected.push(scores[index]);
    index += 1;
  }
  return selected;
}

module.exports = { impactScores, compareRank, rank };
