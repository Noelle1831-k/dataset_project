"use strict";
const { STATUSES, edges, modelProbabilities } = require("./domain");
const compareId = (left, right) => (left < right ? -1 : left > right ? 1 : 0);

function topEdge(match) {
  return Math.max(...edges(match));
}

function topProbability(match) {
  return Math.max(...modelProbabilities(match));
}

function sortKey(match, mode) {
  if (mode === "prob") return [-topProbability(match), match.matchId];
  if (mode === "edge") return [-topEdge(match), match.matchId];
  return [match.matchId];
}

function filterRecords(matches, league, status, sort, limit) {
  const selected = matches.filter((match) => {
    if (league !== null && match.league !== league) return false;
    if (status !== null && match.status !== status) return false;
    return true;
  });
  selected.sort((left, right) => {
    if (sort === "id") return compareId(left.matchId, right.matchId);
    const leftScore = sort === "prob" ? topProbability(left) : topEdge(left);
    const rightScore = sort === "prob" ? topProbability(right) : topEdge(right);
    if (leftScore !== rightScore) return rightScore - leftScore;
    return compareId(left.matchId, right.matchId);
  });
  return selected.slice(0, limit);
}

function leaderboard(matches, league, k) {
  const selected = matches.filter((match) => league === null || match.league === league);
  selected.sort((left, right) => {
    const edgeGap = topEdge(right) - topEdge(left);
    if (edgeGap !== 0) return edgeGap;
    const probGap = topProbability(right) - topProbability(left);
    if (probGap !== 0) return probGap;
    return compareId(left.matchId, right.matchId);
  });
  return selected.slice(0, k);
}

function validStatus(value) {
  return STATUSES.includes(value);
}

module.exports = { topEdge, topProbability, sortKey, filterRecords, leaderboard, validStatus };
