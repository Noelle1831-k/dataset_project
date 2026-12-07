"use strict";

const { bestMatch } = require("./ranking");

function summarize(matches) {
  const count = matches.length;
  let goals = 0;
  let assists = 0;
  let minutes = 0;
  let ratingSum = 0;
  for (const record of matches) {
    goals += record.goals;
    assists += record.assists;
    minutes += record.minutes;
    ratingSum += record.rating;
  }
  let average = 0;
  if (count > 0) {
    average = Math.floor(ratingSum / count);
  }
  const best = bestMatch(matches);
  let bestId = "-";
  if (best.record !== null) {
    bestId = best.record.id;
  }
  return {
    count,
    goals,
    assists,
    minutes,
    average,
    bestId,
    bestScore: best.score,
  };
}

function formatStats(summary) {
  return "STATS " + [
    summary.count,
    summary.goals,
    summary.assists,
    summary.minutes,
    summary.average,
    summary.bestId,
    summary.bestScore,
  ].join(" ");
}

module.exports = { formatStats, summarize };
