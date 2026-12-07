"use strict";

function filterRanked(racers, minTop) {
  const picked = [];
  for (const racer of racers) {
    if (racer.best < 0) {
      continue;
    }
    if (minTop !== undefined && minTop !== null && racer.top < minTop) {
      continue;
    }
    picked.push(racer);
  }
  return picked;
}

function compareRank(left, right) {
  if (left.best !== right.best) {
    return left.best - right.best;
  }
  if (left.bestScore !== right.bestScore) {
    return right.bestScore - left.bestScore;
  }
  if (left.ident === right.ident) {
    return 0;
  }
  return left.ident < right.ident ? -1 : 1;
}

function rank(racers, limit, minTop) {
  const picked = filterRanked(racers, minTop);
  if (limit <= 0) {
    return [];
  }
  picked.sort(compareRank);
  if (picked.length > limit) {
    return picked.slice(0, limit);
  }
  return picked;
}

module.exports = { filterRanked, compareRank, rank };
