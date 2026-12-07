'use strict';

const { collectTasks, openCandidates, totals } = require('./query');
const { pickWithin, rankTasks, sortForPlan } = require('./ranking');

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function formatStats(state) {
  const agg = totals(state);
  let pct = 0;
  if (agg.totalDur > 0) {
    pct = Math.floor(agg.totalDone * 100 / agg.totalDur);
  }
  let avg = 0;
  if (agg.count > 0) {
    avg = Math.floor(agg.totalDone / agg.count);
  }
  const median = medianInt(agg.durations);
  const parts = [
    'STATS', agg.count, agg.done, agg.open, agg.totalDur,
    agg.totalDone, pct, avg, median, agg.habits, agg.habitSum, agg.bestStreak,
  ];
  return parts.join(' ');
}

function formatPlan(state, budget) {
  const rows = sortForPlan(openCandidates(state));
  const picked = pickWithin(rows, budget);
  const lines = ['PLAN ' + picked.placed.length + ' ' + picked.used + ' '
    + (budget - picked.used)];
  for (const item of picked.placed) {
    lines.push('T ' + item.id + ' ' + item.cursor + ' ' + item.left);
  }
  for (const item of picked.skipped) {
    lines.push('S ' + item.id + ' ' + item.left);
  }
  return lines.join('\n');
}

function formatTop(state, limit) {
  const rows = rankTasks(collectTasks(state, null));
  const total = rows.length;
  const shown = total < limit ? total : limit;
  const lines = ['TOP ' + shown];
  for (let index = 0; index < shown; index += 1) {
    const task = rows[index].task;
    const pct = Math.floor(task.done * 100 / task.dur);
    lines.push([
      index + 1, rows[index].id, task.prio, task.done, task.dur, pct,
    ].join(' '));
  }
  return lines.join('\n');
}

module.exports = {
  medianInt,
  formatStats,
  formatPlan,
  formatTop,
};
