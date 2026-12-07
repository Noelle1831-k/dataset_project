"use strict";

const { accuracyBp } = require("./metrics");

const SORT_KEYS = ["pts", "goals", "shots", "acc"];

function matchTotals(match) {
  const goals = match.stats.home.goals + match.stats.away.goals;
  const shots = match.stats.home.shots + match.stats.away.shots;
  const passes = match.stats.home.passes + match.stats.away.passes;
  const completed = match.stats.home.completed + match.stats.away.completed;
  const acc = passes === 0 ? 0 : Math.floor(completed * 10000 / passes);
  const points = match.score.home + match.score.away;
  return { pts: points, goals, shots, acc };
}

function metricValue(match, sortKey) {
  return matchTotals(match)[sortKey];
}

function rankMatches(matches, sortKey, limit) {
  return matches.slice().sort((left, right) => {
    const metricDiff = metricValue(right, sortKey) - metricValue(left, sortKey);
    if (metricDiff !== 0) {
      return metricDiff;
    }
    const goalsDiff =
      (right.stats.home.goals + right.stats.away.goals) -
      (left.stats.home.goals + left.stats.away.goals);
    if (goalsDiff !== 0) {
      return goalsDiff;
    }
    if (left.mid < right.mid) {
      return -1;
    }
    return left.mid > right.mid ? 1 : 0;
  }).slice(0, limit);
}

function scanSide(matches, side, minimumShots) {
  return matches.filter((match) => match.stats[side].shots >= minimumShots);
}

function leaderboardLines(matches, sortKey, limit) {
  const chosen = rankMatches(matches, sortKey, limit);
  const lines = [`LEADERBOARD n=${chosen.length} sort=${sortKey}`];
  for (let i = 0; i < chosen.length; i += 1) {
    const match = chosen[i];
    const totals = matchTotals(match);
    lines.push(
      `RANK ${i + 1} ${match.mid} pts=${totals.pts} goals=${totals.goals} ` +
      `shots=${totals.shots} acc=${totals.acc}`,
    );
  }
  return lines;
}

function accuracyOf(match, side) {
  return accuracyBp(match.stats[side]);
}

module.exports = {
  SORT_KEYS, matchTotals, metricValue, rankMatches,
  scanSide, leaderboardLines, accuracyOf,
};
