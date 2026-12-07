"use strict";

const domain = require("./domain");

const SORTS = ["score", "id", "name"];

function matches(patient, status, plan, minScore, kind) {
  if (status !== null && patient.status !== status) return false;
  if (plan !== null && patient.plan !== plan) return false;
  if (minScore !== null && domain.scoreOf(patient) < minScore) return false;
  if (kind !== null) {
    let found = false;
    for (const item of patient.milestones) {
      if (item.kind === kind) {
        found = true;
        break;
      }
    }
    if (!found) return false;
  }
  return true;
}

function compareText(left, right) {
  if (left < right) return -1;
  return left > right ? 1 : 0;
}

function comparatorFor(sortKey) {
  if (sortKey === "id") {
    return (left, right) => compareText(left.pid, right.pid);
  }
  if (sortKey === "name") {
    return (left, right) => compareText(left.name, right.name) || compareText(left.pid, right.pid);
  }
  return (left, right) => (domain.scoreOf(right) - domain.scoreOf(left))
    || compareText(left.pid, right.pid);
}

function filterPatients(registry, status, plan, minScore, kind, sortKey, limit) {
  const selected = registry.scan()
    .filter((patient) => matches(patient, status, plan, minScore, kind))
    .sort(comparatorFor(sortKey));
  if (limit > 0 && limit < selected.length) return selected.slice(0, limit);
  return selected;
}

function leaderboard(registry, topK) {
  const rows = registry.scan()
    .sort((left, right) => (domain.scoreOf(right) - domain.scoreOf(left))
      || compareText(left.pid, right.pid));
  return rows.slice(0, topK).map((patient, index) => ({ position: index + 1, patient }));
}

module.exports = {
  SORTS,
  matches,
  comparatorFor,
  filterPatients,
  leaderboard,
};
