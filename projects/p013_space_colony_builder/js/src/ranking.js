"use strict";

const TYPE_WEIGHTS = [50, 40, 30, 20, 10];

function weightForType(typeId) {
  if (typeId < 0 || typeId >= TYPE_WEIGHTS.length) {
    return TYPE_WEIGHTS[TYPE_WEIGHTS.length - 1];
  }
  return TYPE_WEIGHTS[typeId];
}

function structureScore(item) {
  return item.level * 1000 + weightForType(item.type);
}

function compareKey(left, right) {
  const difference = structureScore(right) - structureScore(left);
  if (difference !== 0) {
    return difference;
  }
  return left.id - right.id;
}

function rankStructures(state) {
  const ranked = state.structures.slice();
  if (ranked.length === 0) {
    return ranked;
  }
  ranked.sort(compareKey);
  return ranked;
}

function rankIds(state, limit) {
  return rankStructures(state).slice(0, limit).map((item) => item.id);
}

function bestStructure(state) {
  const ranked = rankStructures(state);
  return ranked.length === 0 ? null : ranked[0];
}

module.exports = {
  TYPE_WEIGHTS, weightForType, structureScore, compareKey,
  rankStructures, rankIds, bestStructure
};
