"use strict";

const { modeName } = require("./parser");

function listLegs(store, mode, limit) {
  const rows = [];
  for (const leg of store.ordered()) {
    if (leg.mode !== mode) {
      continue;
    }
    if (leg.dist > limit) {
      continue;
    }
    rows.push(
      "ROW " +
        leg.legId +
        " " +
        modeName(leg.mode) +
        " " +
        leg.src +
        " " +
        leg.dst +
        " " +
        leg.dist +
        " " +
        leg.dur
    );
  }
  return rows;
}

function pickBest(best, cand) {
  if (best === null) {
    return cand;
  }
  if (cand[0] !== best[0]) {
    return cand[0] < best[0] ? cand : best;
  }
  if (cand[2].length !== best[2].length) {
    return cand[2].length < best[2].length ? cand : best;
  }
  for (let pos = 0; pos < cand[2].length; pos += 1) {
    if (cand[2][pos] !== best[2][pos]) {
      return cand[2][pos] < best[2][pos] ? cand : best;
    }
  }
  if (cand[1] !== best[1]) {
    return cand[1] < best[1] ? cand : best;
  }
  return best;
}

function bestRoute(store, src, dst) {
  let best = null;
  const legs = store.ordered();
  for (const first of legs) {
    if (first.src !== src || first.dst !== dst) {
      continue;
    }
    best = pickBest(best, [first.dur, first.dist, [first.legId]]);
  }
  for (const first of legs) {
    if (first.src !== src) {
      continue;
    }
    for (const second of legs) {
      if (second.legId === first.legId) {
        continue;
      }
      if (second.src !== first.dst || second.dst !== dst) {
        continue;
      }
      best = pickBest(best, [
        first.dur + second.dur,
        first.dist + second.dist,
        [first.legId, second.legId],
      ]);
    }
  }
  return best;
}

module.exports = { listLegs, pickBest, bestRoute };
