"use strict";

const analytics = require("./analytics");

function matchesTier(skill, wanted) {
  if (wanted === "ALL") {
    return true;
  }
  return analytics.tierFor(analytics.difficulty(skill)) === wanted;
}

function queryTier(store, wanted) {
  const found = [];
  for (const skill of store.values()) {
    if (!matchesTier(skill, wanted)) {
      continue;
    }
    found.push(skill);
  }
  found.sort((left, right) => left.skillId - right.skillId);
  return found;
}

function queryRange(store, low, high) {
  const found = [];
  for (const skill of store.values()) {
    const score = analytics.difficulty(skill);
    if (score >= low && score <= high) {
      found.push(skill);
    }
  }
  found.sort((left, right) => {
    if (left.skillId !== right.skillId) {
      return left.skillId - right.skillId;
    }
    return left.name.localeCompare(right.name);
  });
  return found;
}

module.exports = { matchesTier, queryTier, queryRange };
