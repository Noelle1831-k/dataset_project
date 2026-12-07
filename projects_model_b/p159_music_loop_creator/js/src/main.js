'use strict';

const fs = require('fs');
const { parseCommand, requireFields, parseInteger } = require('./lexer');
const { INSTRUMENTS } = require('./domain');
const { createRegistry } = require('./registry');
const { createOperations } = require('./ops');
const { createJournal } = require('./journal');
const { selectLoops } = require('./search');
const { renderFilter, detailReport, aggregateReport } = require('./metrics');

function failure(result) {
  return { lines: [`ERR ${result.error}`] };
}

function numberField(values, key, fallback, low, high) {
  const raw = Object.prototype.hasOwnProperty.call(values, key) ? values[key] : String(fallback);
  return parseInteger(raw, low, high);
}

/** Route one command to its domain service and render structured output. */
function dispatch(command, values, registry, operations, journal) {
  if (command === 'DEFINE') {
    const fields = requireFields(values, ['id', 'instrument', 'tempo', 'steps'], []);
    if (!fields.ok) return failure(fields);
    const tempo = numberField(values, 'tempo', 0, 40, 240);
    if (!tempo.ok) return failure(tempo);
    const steps = numberField(values, 'steps', 0, 4, 64);
    if (!steps.ok) return failure(steps);
    const result = operations.define(values.id, values.instrument, tempo.value, steps.value);
    if (!result.ok) return failure(result);
    journal.record(registry);
    return { lines: [result.text] };
  }
  if (command === 'PLACE') {
    const fields = requireFields(values, ['id', 'step', 'note', 'vel'], []);
    if (!fields.ok) return failure(fields);
    const step = numberField(values, 'step', 0, 0, 63);
    if (!step.ok) return failure(step);
    const note = numberField(values, 'note', 0, 0, 127);
    if (!note.ok) return failure(note);
    const vel = numberField(values, 'vel', 0, 1, 127);
    if (!vel.ok) return failure(vel);
    const result = operations.place(values.id, step.value, note.value, vel.value);
    if (!result.ok) return failure(result);
    journal.record(registry);
    return { lines: [result.text] };
  }
  if (command === 'CLEAR') {
    const fields = requireFields(values, ['id', 'step'], []);
    if (!fields.ok) return failure(fields);
    const step = numberField(values, 'step', 0, 0, 63);
    if (!step.ok) return failure(step);
    const result = operations.clear(values.id, step.value);
    if (!result.ok) return failure(result);
    journal.record(registry);
    return { lines: [result.text] };
  }
  if (command === 'UPDATE') {
    const fields = requireFields(values, ['id'], ['tempo', 'steps']);
    if (!fields.ok) return failure(fields);
    if (!Object.prototype.hasOwnProperty.call(values, 'tempo') &&
        !Object.prototype.hasOwnProperty.call(values, 'steps')) {
      return { lines: ['ERR ARG'] };
    }
    let tempo;
    let steps;
    if (Object.prototype.hasOwnProperty.call(values, 'tempo')) {
      tempo = numberField(values, 'tempo', 0, 40, 240);
      if (!tempo.ok) return failure(tempo);
    }
    if (Object.prototype.hasOwnProperty.call(values, 'steps')) {
      steps = numberField(values, 'steps', 0, 4, 64);
      if (!steps.ok) return failure(steps);
    }
    const result = operations.update(
      values.id,
      tempo === undefined ? undefined : tempo.value,
      steps === undefined ? undefined : steps.value,
    );
    if (!result.ok) return failure(result);
    journal.record(registry);
    return { lines: [result.text] };
  }
  if (command === 'FILTER') {
    const fields = requireFields(values, [], ['instrument', 'tempo_min', 'tempo_max', 'sort', 'top']);
    if (!fields.ok) return failure(fields);
    const instrument = Object.prototype.hasOwnProperty.call(values, 'instrument') ? values.instrument : 'all';
    if (instrument !== 'all' && !INSTRUMENTS.includes(instrument)) return { lines: ['ERR ARG'] };
    const minimum = numberField(values, 'tempo_min', 40, 0, 1000);
    if (!minimum.ok) return failure(minimum);
    const maximum = numberField(values, 'tempo_max', 240, 0, 1000);
    if (!maximum.ok) return failure(maximum);
    if (minimum.value > maximum.value) return { lines: ['ERR ARG'] };
    const mode = Object.prototype.hasOwnProperty.call(values, 'sort') ? values.sort : 'id';
    if (!['id', 'tempo', 'density', 'energy', 'hits'].includes(mode)) return { lines: ['ERR ARG'] };
    const top = numberField(values, 'top', 100, 0, 100);
    if (!top.ok) return failure(top);
    const selected = selectLoops(registry, instrument, minimum.value, maximum.value, mode, top.value);
    return { lines: renderFilter(selected) };
  }
  if (command === 'REPORT') {
    const fields = requireFields(values, [], ['id']);
    if (!fields.ok) return failure(fields);
    if (Object.prototype.hasOwnProperty.call(values, 'id')) {
      const loop = registry.get(values.id);
      if (loop === undefined) return { lines: ['ERR NOT_FOUND'] };
      return { lines: detailReport(loop) };
    }
    return { lines: aggregateReport(registry) };
  }
  if (command === 'ROLLBACK') {
    const fields = requireFields(values, ['n'], []);
    if (!fields.ok) return failure(fields);
    const count = numberField(values, 'n', 0, 1, 10000);
    if (!count.ok) return failure(count);
    const result = journal.rollback(registry, count.value);
    if (!result.ok) return failure(result);
    return { lines: [`OK ROLLBACK n=${count.value} depth=${result.depth}`] };
  }
  return { lines: ['ERR UNKNOWN_CMD'] };
}

/** Consume stdin until EOF or an explicit exit verb. */
function run() {
  const registry = createRegistry();
  const operations = createOperations(registry);
  const journal = createJournal();
  const input = fs.readFileSync(0, 'utf8');
  for (const raw of input.split(/\r?\n/)) {
    if (raw.trim() === '') continue;
    const parsed = parseCommand(raw);
    if (!parsed.ok) {
      process.stdout.write(`ERR ${parsed.error}\n`);
      continue;
    }
    if (parsed.command === 'EXIT' || parsed.command === 'QUIT') {
      if (Object.keys(parsed.values).length > 0) {
        process.stdout.write('ERR SYNTAX\n');
        continue;
      }
      break;
    }
    let result;
    try {
      result = dispatch(parsed.command, parsed.values, registry, operations, journal);
    } catch (error) {
      result = { lines: ['ERR INTERNAL'] };
    }
    process.stdout.write(result.lines.join('\n') + '\n');
  }
  return 0;
}

if (require.main === module) process.exitCode = run();
module.exports = { dispatch, run };
