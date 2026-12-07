'use strict';
// Productivity statistics and canonical REPORT output formatting.
const { DONE, MAX_START, PLANNED, SKIPPED } = require('./domain');
const { parseUint } = require('./lexer');

const REPORT_KEYS = ['from', 'to'];

function basisPoints(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  return Math.floor((numerator * 10000) / denominator);
}

function percentileIndex(total, percent) {
  if (total <= 0) {
    return 0;
  }
  const index = Math.floor((percent * total + 99) / 100) - 1;
  return Math.max(0, Math.min(total - 1, index));
}

function computeMetrics(tasks, low, high) {
  const selected = tasks.filter(task => low <= task.start && task.start <= high);
  const count = selected.length;
  const counts = { [DONE]: 0, [PLANNED]: 0, [SKIPPED]: 0 };
  let totalPriority = 0;
  let plannedMinutes = 0;
  const durations = [];
  for (const task of selected) {
    counts[task.status] += 1;
    totalPriority += task.priority;
    durations.push(task.duration);
    if (task.status === PLANNED) {
      plannedMinutes += task.duration;
    }
  }
  durations.sort((first, second) => first - second);
  const median = count ? durations[Math.floor((count - 1) / 2)] : 0;
  const p90 = count ? durations[percentileIndex(count, 90)] : 0;
  const completion = basisPoints(counts[DONE], counts[DONE] + counts[SKIPPED]);
  const window = high - low + 1;
  const load = basisPoints(plannedMinutes, window);
  return {
    count,
    planned: counts[PLANNED],
    done: counts[DONE],
    skipped: counts[SKIPPED],
    minutes: plannedMinutes,
    avg_priority_bps: basisPoints(totalPriority, count),
    median_duration: median,
    p90_duration: p90,
    completion_bps: completion,
    load_bps: Math.min(10000, load),
  };
}

function windowValue(pairs, key, fallback) {
  if (!(key in pairs)) {
    return { value: fallback, error: null };
  }
  const value = parseUint(pairs[key]);
  if (value === null) {
    return { value: null, error: 'FORMAT' };
  }
  if (value < 0 || value > MAX_START) {
    return { value: null, error: 'RANGE' };
  }
  return { value, error: null };
}

function runReport(tasks, pairs) {
  for (const key of Object.keys(pairs)) {
    if (!REPORT_KEYS.includes(key)) {
      return ['ERR ARG'];
    }
  }
  const low = windowValue(pairs, 'from', 0);
  if (low.error) {
    return ['ERR ' + low.error];
  }
  const high = windowValue(pairs, 'to', MAX_START);
  if (high.error) {
    return ['ERR ' + high.error];
  }
  if (low.value > high.value) {
    return ['ERR RANGE'];
  }
  const values = computeMetrics(tasks, low.value, high.value);
  return [`REPORT count=${values.count} planned=${values.planned} ` +
    `done=${values.done} skipped=${values.skipped} ` +
    `minutes=${values.minutes} ` +
    `avg_priority_bps=${values.avg_priority_bps} ` +
    `median_duration=${values.median_duration} ` +
    `p90_duration=${values.p90_duration} ` +
    `completion_bps=${values.completion_bps} ` +
    `load_bps=${values.load_bps}`];
}

module.exports = { runReport, computeMetrics, basisPoints };
