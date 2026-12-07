"use strict";

const ranking = require("./ranking");

const LOAD_CAPS = { CUT: 5, BULK: 8, ENDURANCE: 6, RECOVERY: 3 };

function summarize(state) {
  const items = state.exercises;
  const total = items.length;
  let planned = 0;
  let done = 0;
  let sessions = 0;
  let repsTotal = 0;
  let scoreTotal = 0;
  for (let index = 0; index < items.length; index += 1) {
    const record = items[index];
    planned += record.duration;
    sessions += record.sessions;
    repsTotal += record.totalReps;
    scoreTotal += ranking.recordScore(record);
    if (record.sessions > 0) {
      done += 1;
    }
  }
  const avgScore = total === 0 ? 0 : Math.floor(scoreTotal / total);
  let progress = 0;
  if (state.target > 0) {
    progress = Math.min(10000, Math.floor(planned * 10000 / state.target));
  }
  const best = ranking.bestRecord(state);
  const topId = best === null ? "-" : best.id;
  return {
    total: total, planned: planned, done: done, sessions: sessions,
    reps: repsTotal, avg: avgScore, target: state.target,
    progress: progress, top: topId,
  };
}

function formatStats(state) {
  const stats = summarize(state);
  return "STATS total=" + stats.total + " planned=" + stats.planned +
    " done=" + stats.done + " sessions=" + stats.sessions +
    " reps=" + stats.reps + " avg=" + stats.avg +
    " target=" + stats.target + " progress=" + stats.progress +
    " top=" + stats.top;
}

function recoveryDays(state) {
  let days = state.target >= 300 ? 2 : 1;
  if (state.sport === "SWIM" || state.sport === "HIIT") {
    days += 1;
  }
  if (days > 3) {
    days = 3;
  }
  return days;
}

function formatTips(state) {
  const pct = LOAD_CAPS[state.goal];
  const days = recoveryDays(state);
  return [
    "TIP warmup 10min mobility before " + state.sport,
    "TIP load cap " + pct + "% weekly increase",
    "TIP recovery " + days + " days per week",
  ];
}

module.exports = {
  LOAD_CAPS, summarize, formatStats, recoveryDays, formatTips,
};
