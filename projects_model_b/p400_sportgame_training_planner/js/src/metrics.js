/** Statistical evaluation and canonical report/leaderboard rendering. */
"use strict";

const { COMPLETED } = require("./domain");

function bandForTotal(total) {
  if (total < 100) {
    return "ROOKIE";
  }
  if (total < 300) {
    return "STEADY";
  }
  if (total < 600) {
    return "STRONG";
  }
  return "ELITE";
}

function evaluateMetrics(athlete, plans) {
  const scores = [];
  for (const plan of plans) {
    if (plan.athleteId === athlete.athleteId && plan.status === COMPLETED) {
      scores.push(plan.score);
    }
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  const sessions = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const average = sessions === 0 ? 0 : Math.floor(total / sessions);
  const best = sessions === 0 ? 0 : Math.max(...ordered);
  let median = 0;
  if (sessions > 0) {
    const middle = Math.floor(sessions / 2);
    if (sessions % 2 === 1) {
      median = ordered[middle];
    } else {
      median = Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
    }
  }
  return { sessions, total, average, best, median, band: bandForTotal(total) };
}

function renderReport(athlete, plans) {
  const stats = evaluateMetrics(athlete, plans);
  return `OK REPORT athlete=${athlete.athleteId} sport=${athlete.sport} sessions=${stats.sessions} total=${stats.total} avg=${stats.average} best=${stats.best} median=${stats.median} fatigue=${athlete.fatigue} band=${stats.band}`;
}

function renderLeaderboard(rows) {
  const lines = [`OK LEADERBOARD count=${rows.length}`];
  rows.forEach((athlete, index) => {
    lines.push(`#${index + 1} athlete=${athlete.athleteId} sport=${athlete.sport} total=${athlete.total} sessions=${athlete.completed}`);
  });
  return lines;
}

module.exports = { bandForTotal, evaluateMetrics, renderReport, renderLeaderboard };
