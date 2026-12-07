'use strict';

const { collectParams, parseInteger, isValidName } = require('./lexer');
const { absorbSample, createSeries, parseMode, scoreBps, statusOf } = require('./domain');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');

const MUTATION_KEYS = ['id', 'metric', 'baseline', 'threshold', 'mode'];

function checkKeys(params, required, allowed) {
  const keys = Object.keys(params);
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) throw new Error('BAD_ARG');
  }
  for (const key of keys) {
    if (!allowed.includes(key)) throw new Error('BAD_ARG');
  }
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    const params = collectParams(tokens);
    checkKeys(params, ['id', 'metric', 'baseline', 'threshold'], MUTATION_KEYS);
    if (!isValidName(params.id) || !isValidName(params.metric)) throw new Error('BAD_ARG');
    const baseline = parseInteger(params.baseline);
    const threshold = parseInteger(params.threshold, 1, 1000000000);
    const mode = parseMode(params.mode || 'BOTH');
    const series = createSeries(params.id, params.metric, baseline, threshold, mode);
    registry.add(series);
    journal.record(registry, 'REGISTER');
    return [`OK REGISTER id=${params.id} metric=${params.metric} baseline=${baseline} threshold=${threshold} mode=${mode}`];
  }

  function sample(tokens) {
    const params = collectParams(tokens);
    checkKeys(params, ['id', 'value'], ['id', 'value']);
    if (!isValidName(params.id)) throw new Error('BAD_ARG');
    const value = parseInteger(params.value);
    const series = registry.get(params.id);
    const score = absorbSample(series, value);
    journal.record(registry, 'SAMPLE');
    return [`SAMPLE id=${params.id} value=${value} score=${score} status=${statusOf(score)} alerts=${series.alerts}`];
  }

  function update(tokens) {
    const params = collectParams(tokens);
    if (Object.keys(params).length === 0) throw new Error('BAD_ARG');
    checkKeys(params, ['id'], MUTATION_KEYS);
    if (!isValidName(params.id)) throw new Error('BAD_ARG');
    const ident = params.id;
    const series = registry.get(ident);
    delete params.id;
    if (Object.keys(params).length === 0) throw new Error('BAD_ARG');
    if ('metric' in params) {
      if (!isValidName(params.metric)) throw new Error('BAD_ARG');
      registry.retag(series, params.metric);
    }
    if ('baseline' in params) series.baseline = parseInteger(params.baseline);
    if ('threshold' in params) series.threshold = parseInteger(params.threshold, 1, 1000000000);
    if ('mode' in params) series.mode = parseMode(params.mode);
    if (series.values.length > 0) {
      series.score = scoreBps(series.latest, series.baseline, series.threshold, series.mode);
    }
    journal.record(registry, 'UPDATE');
    return [`OK UPDATE id=${ident} baseline=${series.baseline} threshold=${series.threshold} mode=${series.mode}`];
  }

  function remove(tokens) {
    const params = collectParams(tokens);
    checkKeys(params, ['id'], ['id']);
    if (!isValidName(params.id)) throw new Error('BAD_ARG');
    registry.remove(params.id);
    journal.record(registry, 'REMOVE');
    return [`OK REMOVE id=${params.id}`];
  }

  function rollback(tokens) {
    const params = collectParams(tokens);
    checkKeys(params, ['steps'], ['steps']);
    const steps = parseInteger(params.steps, 1, 100000);
    const result = journal.rollback(registry, steps);
    return [`OK ROLLBACK undone=${result.undone} remaining=${result.remaining}`];
  }

  return { registry, journal, register, sample, update, remove, rollback };
}

module.exports = { createEngine };
