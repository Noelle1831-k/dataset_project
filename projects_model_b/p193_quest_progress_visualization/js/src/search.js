"use strict";

const { statusValue, percentBps, snapshotRow } = require("./domain");

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function primaryValue(quest, sortKey) {
  if (sortKey === "reward") return quest.reward;
  if (sortKey === "progress") return percentBps(quest);
  return null;
}

function sortQuests(quests, sortKey, direction) {
  const ranked = quests.slice();
  ranked.sort((left, right) => {
    if (sortKey === "id") {
      const comparison = compareIds(left, right);
      return direction === "desc" ? -comparison : comparison;
    }
    const leftValue = primaryValue(left, sortKey);
    const rightValue = primaryValue(right, sortKey);
    if (leftValue !== rightValue) {
      return direction === "desc" ? rightValue - leftValue : leftValue - rightValue;
    }
    return compareIds(left, right);
  });
  return ranked;
}

function matches(quest, criteria) {
  if (criteria.status !== null && quest.status !== statusValue(criteria.status)) {
    return false;
  }
  return quest.reward >= criteria.min && quest.reward <= criteria.max;
}

function filterQuests(quests, criteria) {
  const selected = [];
  for (const quest of quests) {
    if (matches(quest, criteria)) selected.push(quest);
  }
  const ordered = sortQuests(selected, criteria.sort, criteria.dir);
  const shown = ordered.slice(0, criteria.limit);
  const lines = [`FILTER matched=${selected.length} count=${shown.length}`];
  for (const quest of shown) lines.push(`Q ${snapshotRow(quest)}`);
  return lines;
}

function buildLeaderboard(quests, count) {
  const ranked = quests.slice().sort((left, right) => {
    if (left.reward !== right.reward) return right.reward - left.reward;
    return compareIds(left, right);
  });
  const chosen = ranked.slice(0, count);
  const lines = [`LEADERBOARD count=${chosen.length}`];
  chosen.forEach((quest, index) => {
    lines.push(`RANK ${index + 1} id=${quest.id} reward=${quest.reward} percent=${percentBps(quest)}`);
  });
  return lines;
}

module.exports = { compareIds, primaryValue, sortQuests, matches, filterQuests, buildLeaderboard };
