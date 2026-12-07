"use strict";

function compareCandidates(a, b) {
  if (a.matches !== b.matches) {
    return b.matches - a.matches;
  }
  if (a.r1 !== b.r1) {
    return a.r1 - b.r1;
  }
  if (a.c1 !== b.c1) {
    return a.c1 - b.c1;
  }
  if (a.r2 !== b.r2) {
    return a.r2 - b.r2;
  }
  return a.c2 - b.c2;
}

function bestSwap(candidates) {
  if (candidates.length === 0) {
    return null;
  }
  const ordered = candidates.slice().sort(compareCandidates);
  return ordered[0];
}

function rankColors(counts) {
  const order = [];
  for (let i = 0; i < counts.length; i += 1) {
    order.push(i);
  }
  order.sort((a, b) => {
    if (counts[a] !== counts[b]) {
      return counts[b] - counts[a];
    }
    return a - b;
  });
  return order;
}

function topColor(counts) {
  const order = rankColors(counts);
  return order.length > 0 ? order[0] : -1;
}

module.exports = { compareCandidates, bestSwap, rankColors, topColor };
