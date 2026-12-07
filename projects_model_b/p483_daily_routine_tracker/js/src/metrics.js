"use strict";

const { SLOTS, isScheduled, daysLabel, scheduledCount, statusFor } = require("./domain");

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function metricValue(stats, metric) {
  if (metric === "minutes") return stats.total;
  return stats[metric];
}

function evaluateMetrics(routine) {
  const loggedValues = routine.logs.filter((value) => value >= 0);
  let total = 0;
  for (const value of loggedValues) total += value;
  const logged = loggedValues.length;
  const mean = logged === 0 ? 0 : Math.floor(total / logged);
  const median = lowerMedian(loggedValues);
  const scheduled = scheduledCount(routine.daysMask);
  let met = 0;
  let streak = 0;
  let current = 0;
  for (let slot = 0; slot < SLOTS; slot += 1) {
    if (!isScheduled(routine.daysMask, slot)) continue;
    const value = routine.logs[slot];
    if (value >= 0 && value >= routine.target) {
      met += 1;
      current += 1;
      if (current > streak) streak = current;
    } else {
      current = 0;
    }
  }
  const adherence = scheduled === 0 ? 0 : Math.floor(met * 10000 / scheduled);
  const score = adherence + routine.priority * 100 + streak * 50;
  return { id: routine.id, name: routine.name, target: routine.target,
    priority: routine.priority, days: daysLabel(routine.daysMask), logged,
    total, mean, median, met, scheduled, adherence, streak,
    status: statusFor(logged, adherence), score };
}

function formatReport(stats) {
  return `REPORT id=${stats.id} name=${stats.name} target=${stats.target} ` +
    `priority=${stats.priority} days=${stats.days} logged=${stats.logged} ` +
    `total=${stats.total} mean=${stats.mean} median=${stats.median} ` +
    `met=${stats.met} scheduled=${stats.scheduled} adherence=${stats.adherence} ` +
    `streak=${stats.streak} status=${stats.status} score=${stats.score}`;
}

function formatBoardHeader(metric, count) {
  return `LEADERBOARD metric=${metric} count=${count}`;
}

function formatRank(rank, stats, metric) {
  return `RANK rank=${rank} id=${stats.id} metric=${metric} ` +
    `value=${metricValue(stats, metric)} adherence=${stats.adherence} ` +
    `streak=${stats.streak} total=${stats.total} priority=${stats.priority}`;
}

module.exports = { evaluateMetrics, metricValue, formatReport,
  formatBoardHeader, formatRank };
