'use strict';

const fs = require('fs');
const { ParseError, parseCommand } = require('./lexer');
const { createEngine } = require('./ops');
const { applyFilter } = require('./search');
const { renderReport } = require('./metrics');

function dispatch(engine, command, tokens) {
  if (command === 'REGISTER') return { ok: true, lines: engine.register(tokens), stop: false };
  if (command === 'SAMPLE') return { ok: true, lines: engine.sample(tokens), stop: false };
  if (command === 'UPDATE') return { ok: true, lines: engine.update(tokens), stop: false };
  if (command === 'REMOVE') return { ok: true, lines: engine.remove(tokens), stop: false };
  if (command === 'FILTER') return { ok: true, lines: applyFilter(engine.registry, tokens), stop: false };
  if (command === 'REPORT') return { ok: true, lines: renderReport(engine.registry, tokens), stop: false };
  if (command === 'ROLLBACK') return { ok: true, lines: engine.rollback(tokens), stop: false };
  if (command === 'EXIT') {
    if (tokens.length !== 0) throw new ParseError('BAD_ARG');
    return { ok: true, lines: [], stop: true };
  }
  throw new ParseError('UNKNOWN_CMD');
}

function executeLine(engine, raw) {
  const line = raw.trim();
  if (line.length === 0) return { ok: true, lines: [], stop: false };
  try {
    const parsed = parseCommand(line);
    return dispatch(engine, parsed.command, parsed.tokens);
  } catch (error) {
    const code = error.code || error.message || 'BAD_ARG';
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
}

function run(text, output) {
  const engine = createEngine();
  const lines = text.split('\n');
  for (const raw of lines) {
    const result = executeLine(engine, raw);
    for (const line of result.lines) output.write(`${line}\n`);
    if (result.stop) break;
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, 'utf8');
  run(input, process.stdout);
  process.exitCode = 0;
}

if (require.main === module) main();
module.exports = { dispatch, executeLine, run };
