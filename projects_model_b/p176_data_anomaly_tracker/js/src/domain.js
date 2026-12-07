'use strict';

const MODES = ['BOTH', 'HIGH', 'LOW'];
const SCORE_MAX = 10000;

function createSeries(ident, metric, baseline, threshold, mode) {
  if (!ident || !metric || !Number.isInteger(threshold) || threshold < 1) {
    throw new Error('BAD_ARG');
  }
  return {
    ident,
    metric,
    baseline,
    threshold,
    mode,
    values: [],
    alerts: 0,
    total: 0,
    low: 0,
    high: 0,
    latest: 0,
    score: 0,
  };
}

function parseMode(token) {
  const mode = token.toUpperCase();
  if (!MODES.includes(mode)) throw new Error('BAD_ARG');
  return mode;
}

function deviation(value, baseline, mode) {
  const delta = value - baseline;
  if (mode === 'HIGH') return Math.max(0, delta);
  if (mode === 'LOW') return Math.max(0, -delta);
  return Math.abs(delta);
}

function scoreBps(value, baseline, threshold, mode) {
  const raw = deviation(value, baseline, mode) * SCORE_MAX;
  return Math.min(SCORE_MAX, Math.trunc(raw / threshold));
}

function statusOf(score) {
  return score >= SCORE_MAX ? 'ALERT' : 'NORMAL';
}

function absorbSample(series, value) {
  series.values.push(value);
  series.total += value;
  series.latest = value;
  if (series.values.length === 1) {
    series.low = value;
    series.high = value;
  } else {
    series.low = Math.min(series.low, value);
    series.high = Math.max(series.high, value);
  }
  series.score = scoreBps(value, series.baseline, series.threshold, series.mode);
  if (series.score >= SCORE_MAX) series.alerts += 1;
  return series.score;
}

module.exports = { MODES, SCORE_MAX, createSeries, parseMode, deviation, scoreBps, statusOf, absorbSample };
