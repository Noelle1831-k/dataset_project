"use strict";

const { scorePlan } = require("./domain");

function filterPlans(plans, sector, minimum) {
  return plans.filter((plan) => {
    if (sector !== undefined && plan.sector !== sector) {
      return false;
    }
    return scorePlan(plan) >= minimum;
  });
}

function compareId(left, right) {
  if (left.pid < right.pid) return -1;
  if (left.pid > right.pid) return 1;
  return 0;
}

function sortPlans(plans, mode) {
  const ordered = plans.slice();
  if (mode === "id") {
    ordered.sort(compareId);
    return ordered;
  }
  if (mode === "progress") {
    ordered.sort((left, right) => {
      if (left.progress !== right.progress) return right.progress - left.progress;
      return compareId(left, right);
    });
    return ordered;
  }
  ordered.sort((left, right) => {
    const leftScore = scorePlan(left);
    const rightScore = scorePlan(right);
    if (leftScore !== rightScore) return rightScore - leftScore;
    return compareId(left, right);
  });
  return ordered;
}

function topK(plans, limit) {
  return limit <= 0 ? [] : plans.slice(0, limit);
}

function rankPlans(plans, sector, minimum, mode, limit) {
  const filtered = filterPlans(plans, sector, minimum);
  const ordered = sortPlans(filtered, mode);
  return { matched: filtered, shown: topK(ordered, limit) };
}

module.exports = { filterPlans, sortPlans, topK, rankPlans };
