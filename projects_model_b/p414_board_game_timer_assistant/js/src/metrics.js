"use strict";

const domain = require("./domain");

function evaluateMetrics(values) {
  const count = values.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0 };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ordered[middle]
    : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  const index = Math.floor(((count - 1) * 9) / 10);
  return { count, mean: Math.floor(total / count), median, p90: ordered[index] };
}

function renderFilter(rows) {
  const lines = [`FILTER count=${rows.length}`];
  for (const timer of rows) {
    lines.push(`ROW id=${timer.ident} phase=${timer.phase} state=${timer.status} turns=${timer.turns} remaining=${domain.remaining(timer)} alert=${timer.flagged ? "yes" : "no"}`);
  }
  return lines;
}

function renderRank(rows) {
  const lines = [`RANK count=${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const timer = rows[i];
    lines.push(`RANK pos=${i + 1} id=${timer.ident} remaining=${domain.remaining(timer)} phase=${timer.phase}`);
  }
  return lines;
}

function renderStats(items, ticks, rollbacks) {
  const values = [];
  let active = 0;
  let paused = 0;
  let finished = 0;
  let alerts = 0;
  let totalTurns = 0;
  for (const timer of items) {
    values.push(timer.used);
    alerts += timer.alerts;
    totalTurns += timer.totalTurns;
    if (timer.status === domain.ACTIVE) {
      active += 1;
    } else if (timer.status === domain.PAUSED) {
      paused += 1;
    } else if (timer.status === domain.FINISHED) {
      finished += 1;
    }
  }
  const rollup = evaluateMetrics(values);
  return [`STATS count=${items.length} active=${active} paused=${paused} finished=${finished} alerts=${alerts} mean=${rollup.mean} median=${rollup.median} p90=${rollup.p90} total_turns=${totalTurns} ticks=${ticks} rollbacks=${rollbacks}`];
}

module.exports = { evaluateMetrics, renderFilter, renderRank, renderStats };
