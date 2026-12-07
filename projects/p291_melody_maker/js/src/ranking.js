"use strict";

const SCALE_BONUS = 1500;

function inScale(store, pitch) {
  if (pitch < 0) {
    return false;
  }
  return ((store.mask() >> (pitch % 12)) & 1) === 1;
}

function score(store, ev) {
  const base = ev.dur * ev.vel + ev.pitch * 7;
  if (inScale(store, ev.pitch)) {
    return base + SCALE_BONUS;
  }
  return base;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rank(store, k) {
  const rows = [];
  for (let i = 0; i < store.events.length; i += 1) {
    const ev = store.events[i];
    rows.push([ev.id, score(store, ev)]);
  }
  rows.sort((pairA, pairB) => {
    if (pairA[1] !== pairB[1]) {
      return pairB[1] - pairA[1];
    }
    return compareIds(pairA[0], pairB[0]);
  });
  const limit = k > rows.length ? rows.length : k;
  const ranked = [];
  for (let place = 0; place < limit; place += 1) {
    ranked.push([place + 1, rows[place][0], rows[place][1]]);
  }
  return ranked;
}

module.exports = { score, inScale, rank, SCALE_BONUS };
