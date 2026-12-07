'use strict';

const { collectParams, parseInteger } = require('./lexer');
const { SCORE_MAX, statusOf } = require('./domain');

const SORTS = ['score', 'id', 'samples', 'alerts'];

function compareId(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function compareRows(order) {
  return (left, right) => {
    let primary = 0;
    if (order === 'samples') primary = right.values.length - left.values.length;
    else if (order === 'alerts') primary = right.alerts - left.alerts;
    else if (order === 'score') primary = right.score - left.score;
    return primary === 0 ? compareId(left, right) : primary;
  };
}

function matches(series, metric, status, minScore) {
  if (metric !== null && series.metric !== metric) return false;
  if (status !== null && statusOf(series.score) !== status) return false;
  return series.score >= minScore;
}

function applyFilter(registry, tokens) {
  const params = collectParams(tokens);
  const allowed = ['metric', 'status', 'min_score', 'sort', 'limit'];
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new Error('BAD_ARG');
  }
  const metric = params.metric || null;
  const status = params.status ? params.status.toUpperCase() : null;
  if (status !== null && status !== 'ALERT' && status !== 'NORMAL') throw new Error('BAD_ARG');
  const minScore = parseInteger(params.min_score || '0', 0, SCORE_MAX);
  const order = (params.sort || 'score').toLowerCase();
  if (!SORTS.includes(order)) throw new Error('BAD_ARG');
  const limit = parseInteger(params.limit || '10', 1, 100);
  const rows = registry.all().filter((series) => matches(series, metric, status, minScore));
  rows.sort(compareRows(order));
  const selected = rows.slice(0, limit);
  const lines = [`FILTER count=${selected.length}`];
  for (const series of selected) {
    lines.push(`ROW id=${series.ident} metric=${series.metric} status=${statusOf(series.score)} score=${series.score} samples=${series.values.length} alerts=${series.alerts}`);
  }
  return lines;
}

module.exports = { applyFilter, SORTS };
