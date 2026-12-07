"use strict";
const { ageGap, commonInterestCount, sameCityCount } = require("./query");
const { compareIds } = require("./store");

function compatibilityScore(target, candidate, shared) {
  let score = shared * 50;
  score += sameCityCount(target, candidate) * 20;
  const gap = ageGap(target, candidate);
  if (gap < 20) {
    score += 20 - gap;
  }
  return score;
}

function rankMatches(store, target, limit) {
  const rows = [];
  for (const candidate of store.allProfiles()) {
    if (candidate.id === target.id) {
      continue;
    }
    const shared = commonInterestCount(candidate, target.interests);
    const gap = ageGap(target, candidate);
    const score = compatibilityScore(target, candidate, shared);
    rows.push({
      id: candidate.id,
      score,
      shared,
      same_city: sameCityCount(target, candidate),
      age_gap: gap,
    });
  }
  rows.sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    if (right.shared !== left.shared) {
      return right.shared - left.shared;
    }
    if (left.age_gap !== right.age_gap) {
      return left.age_gap - right.age_gap;
    }
    return compareIds(left.id, right.id);
  });
  return rows.slice(0, limit);
}

function rankSearch(rows) {
  rows.sort((left, right) => {
    if (right.shared !== left.shared) {
      return right.shared - left.shared;
    }
    if (left.age !== right.age) {
      return left.age - right.age;
    }
    return compareIds(left.id, right.id);
  });
  return rows;
}

module.exports = { compatibilityScore, rankMatches, rankSearch };
