"use strict";

const MAX_CANDIDATES = 5;

function overlapCount(left, right) {
  let total = 0;
  for (const item of left) {
    if (right.includes(item)) {
      total += 1;
    }
  }
  return total;
}

function scoreSets(caseSymptoms, conditionSymptoms) {
  const overlap = overlapCount(caseSymptoms, conditionSymptoms);
  const unionSize = caseSymptoms.length + conditionSymptoms.length - overlap;
  if (overlap === 0 || unionSize === 0) {
    return [0, 0];
  }
  const basisPoints = Math.floor((10000 * overlap) / unionSize);
  return [overlap, basisPoints];
}

function rankConditions(store, symptoms) {
  const candidates = [];
  for (const condition of store.conditions.values()) {
    const [overlap, score] = scoreSets(symptoms, condition.symptoms);
    if (overlap === 0) {
      continue;
    }
    candidates.push({ condition, match: score });
  }
  candidates.sort((left, right) => {
    if (left.match !== right.match) {
      return right.match - left.match;
    }
    if (left.condition.severity !== right.condition.severity) {
      return right.condition.severity - left.condition.severity;
    }
    if (left.condition.cost !== right.condition.cost) {
      return left.condition.cost - right.condition.cost;
    }
    if (left.condition.condId < right.condition.condId) {
      return -1;
    }
    return left.condition.condId > right.condition.condId ? 1 : 0;
  });
  return candidates.slice(0, MAX_CANDIDATES);
}

module.exports = { overlapCount, scoreSets, rankConditions };
