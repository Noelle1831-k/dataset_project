"use strict";

const store = require("./store");

function rankScore(target) {
  return target.priority * 1000 + target.value * 2 - target.distance;
}

function compareTargets(left, right) {
  const leftScore = rankScore(left);
  const rightScore = rankScore(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  if (left.value !== right.value) {
    return right.value - left.value;
  }
  if (left.distance !== right.distance) {
    return left.distance - right.distance;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankTargets(targets, limit) {
  const ordered = targets.slice().sort(compareTargets);
  if (ordered.length > limit) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function bestActive(state) {
  const candidates = state.targets.filter((target) => target.status === store.ACTIVE);
  if (candidates.length === 0) {
    return null;
  }
  return rankTargets(candidates, 1)[0];
}

module.exports = { rankScore, compareTargets, rankTargets, bestActive };
