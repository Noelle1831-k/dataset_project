'use strict';

const { collectParams, isValidName } = require('./lexer');
const { statusOf } = require('./domain');

function signedDivide(total, count) {
  return Math.trunc(total / count);
}

function lowerMedian(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.trunc(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return signedDivide(ordered[middle - 1] + ordered[middle], 2);
}

function renderReport(registry, tokens) {
  const params = collectParams(tokens);
  const keys = Object.keys(params);
  if (keys.length !== 1 || !Object.prototype.hasOwnProperty.call(params, 'id')) throw new Error('BAD_ARG');
  if (!isValidName(params.id)) throw new Error('BAD_ARG');
  const series = registry.get(params.id);
  const count = series.values.length;
  if (count === 0) throw new Error('EMPTY');
  const mean = signedDivide(series.total, count);
  const median = lowerMedian(series.values);
  return [`REPORT id=${series.ident} metric=${series.metric} samples=${count} alerts=${series.alerts} min=${series.low} max=${series.high} mean=${mean} median=${median} latest=${series.latest} score=${series.score} status=${statusOf(series.score)}`];
}

module.exports = { signedDivide, lowerMedian, renderReport };
