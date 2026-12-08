'use strict';

/** Table-driven command router and stdin -> stdout session loop. */

const { checkKeys, decodeInt, decodeMode, parsePairs, tokenize } = require('./lexer');
const { createEngine } = require('./ops');
const metrics = require('./metrics');
const search = require('./search');

const EXIT_WORDS = ['EXIT', 'QUIT'];

function handleLine(text, engine) {
  const tokens = tokenize(text);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  if (EXIT_WORDS.includes(command)) {
    return { lines: [], stop: true };
  }
  const parsed = parsePairs(tokens.slice(1));
  if (parsed.err !== null) {
    return { lines: ['ERR ' + parsed.err], stop: false };
  }
  const keyErr = checkKeys(command, parsed.pairs);
  if (keyErr !== null) {
    return { lines: ['ERR ' + keyErr], stop: false };
  }
  return { lines: route(command, parsed.pairs, engine), stop: false };
}

function route(command, pairs, engine) {
  if (command === 'DEFINE') {
    const err = engine.define(pairs);
    return [err !== null ? 'ERR ' + err : 'OK DEFINE id=' + pairs.id];
  }
  if (command === 'UPDATE') {
    const err = engine.update(pairs);
    return [err !== null ? 'ERR ' + err : 'OK UPDATE id=' + pairs.id];
  }
  if (command === 'REMOVE') {
    const err = engine.remove(pairs);
    return [err !== null ? 'ERR ' + err : 'OK REMOVE id=' + pairs.id];
  }
  if (command === 'ROLLBACK') {
    const err = engine.rollback(pairs);
    return [err !== null ? 'ERR ' + err : 'OK ROLLBACK steps=' + pairs.steps
      + ' restored=' + engine.registry.count()];
  }
  if (command === 'FILTER') {
    const crit = search.collectCriteria(pairs);
    if (crit.err !== null) {
      return ['ERR ' + crit.err];
    }
    return metrics.formatFilter(search.select(engine.registry, crit.crit));
  }
  if (command === 'LEADERBOARD') {
    return routeLeaderboard(pairs, engine);
  }
  if (command === 'REPORT') {
    return routeReport(pairs, engine);
  }
  return ['ERR SYNTAX'];
}

function routeLeaderboard(pairs, engine) {
  if (!Object.prototype.hasOwnProperty.call(pairs, 'key')) {
    return ['ERR SYNTAX'];
  }
  const decoded = decodeMode('key', pairs.key);
  if (decoded.err !== null) {
    return ['ERR ' + decoded.err];
  }
  let top = 3;
  if (Object.prototype.hasOwnProperty.call(pairs, 'top')) {
    const probe = decodeInt('top', pairs.top);
    if (probe.err !== null) {
      return ['ERR ' + probe.err];
    }
    top = probe.value;
  }
  const items = search.topK(engine.registry, decoded.value.toLowerCase(), top);
  if (items.length === 0) {
    return ['ERR EMPTY'];
  }
  return metrics.formatLeaderboard(decoded.value.toLowerCase(), items);
}

function routeReport(pairs, engine) {
  const hasId = Object.prototype.hasOwnProperty.call(pairs, 'id');
  const hasMode = Object.prototype.hasOwnProperty.call(pairs, 'mode');
  if (hasId === hasMode) {
    return ['ERR ARG'];
  }
  if (hasMode) {
    const decoded = decodeMode('mode', pairs.mode);
    if (decoded.err !== null) {
      return ['ERR ' + decoded.err];
    }
    if (engine.registry.count() === 0) {
      return ['ERR EMPTY'];
    }
    return metrics.formatReportAll(engine.registry);
  }
  const tex = engine.registry.get(pairs.id);
  if (tex === undefined) {
    return ['ERR NOT_FOUND'];
  }
  return metrics.formatReport(tex);
}

function runSession(raw) {
  const engine = createEngine();
  const out = [];
  for (const line of raw.split('\n')) {
    const result = handleLine(line.replace(/\r$/, ''), engine);
    for (const item of result.lines) {
      out.push(item);
    }
    if (result.stop) {
      break;
    }
  }
  return out;
}

function main() {
  const fs = require('fs');
  const raw = fs.readFileSync(0, 'utf8');
  const out = runSession(raw);
  if (out.length > 0) {
    process.stdout.write(out.join('\n') + '\n');
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { EXIT_WORDS, handleLine, main, route, routeLeaderboard, routeReport, runSession };
