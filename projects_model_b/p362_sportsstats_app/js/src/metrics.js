"use strict";

const domain = require("./domain");

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function summarize(players) {
  const count = players.length;
  if (count === 0) {
    return null;
  }
  let totalImpact = 0;
  const points = [];
  const impacts = [];
  for (const player of players) {
    totalImpact += domain.playerImpact(player);
    points.push(player.points);
    impacts.push(domain.playerImpact(player));
  }
  const ordered = players.slice();
  ordered.sort((left, right) => {
    const difference = domain.playerImpact(right) - domain.playerImpact(left);
    if (difference !== 0) {
      return difference;
    }
    return left.playerId < right.playerId ? -1 : left.playerId > right.playerId ? 1 : 0;
  });
  return {
    count,
    meanImpact: Math.floor(totalImpact / count),
    medianPoints: percentile(points, 50),
    p90Impact: percentile(impacts, 90),
    leader: ordered[0],
  };
}

function renderPlayer(player) {
  return "PLAYER id=" + player.playerId + " name=" + player.name +
    " sport=" + player.sport + " team=" + player.team + " rating=" + player.rating +
    " games=" + player.games + " wins=" + player.wins + " draws=" + player.draws +
    " points=" + player.points + " assists=" + player.assists +
    " minutes=" + player.minutes + " impact=" + domain.playerImpact(player) +
    " efficiency=" + domain.playerEfficiency(player);
}

function renderRanking(rows, metricName) {
  const lines = [];
  for (let index = 0; index < rows.length; index += 1) {
    const player = rows[index];
    lines.push("rank=" + (index + 1) + " id=" + player.playerId +
      " name=" + player.name + " team=" + player.team +
      " value=" + domain.playerMetric(player, metricName));
  }
  return lines;
}

function renderSummary(data) {
  if (data === null) {
    return [];
  }
  return [
    "SUMMARY count=" + data.count,
    "MEAN_IMPACT value=" + data.meanImpact,
    "MEDIAN_POINTS value=" + data.medianPoints,
    "P90_IMPACT value=" + data.p90Impact,
    "TOP id=" + data.leader.playerId + " value=" + domain.playerImpact(data.leader),
    "END",
  ];
}

module.exports = { percentile, summarize, renderPlayer, renderRanking, renderSummary };
