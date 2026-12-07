'use strict';

// Command router plus the stdin -> stdout line loop.

const fs = require('fs');

const { LexError, parseFields, requireKeys, splitCommand, tokenize } = require('./lexer');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { createEngine } = require('./ops');
const { computeReport, renderLeaderboard, renderSelection } = require('./metrics');
const { leaderboard, select } = require('./search');

const ROUTES = {
  REGISTER: (engine, fields) => engine.register(fields),
  CLOSE: (engine, fields) => engine.close(fields),
  REFUND: (engine, fields) => engine.refund(fields),
  INSPECT: (engine, fields) => engine.inspect(fields),
  FILTER: (engine, fields) => renderSelection(select(engine.registry, fields)),
  LEADERBOARD: (engine, fields) => renderLeaderboard(leaderboard(engine.registry, fields)),
  REPORT: (engine, fields) => {
    requireKeys(fields, []);
    return computeReport(engine.registry);
  },
  ROLLBACK: (engine, fields) => engine.rollback(fields),
};

function dispatch(engine, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const split = splitCommand(tokens);
  if (split.verb === 'EXIT' || split.verb === 'QUIT') {
    return { ok: true, lines: [], stop: true };
  }
  const route = ROUTES[split.verb];
  if (route === undefined) {
    throw new LexError('ERR SYNTAX', split.verb);
  }
  const lines = route(engine, parseFields(split.args));
  return { ok: true, lines, stop: false };
}

function run() {
  const engine = createEngine(createRegistry(), createJournal());
  const input = fs.readFileSync(0, 'utf8');
  const rows = input.split('\n');
  for (let index = 0; index < rows.length; index += 1) {
    let result;
    try {
      result = dispatch(engine, rows[index]);
    } catch (error) {
      const code = error instanceof LexError ? error.code : 'ERR SYNTAX';
      process.stdout.write(code + '\n');
      continue;
    }
    if (result.stop) {
      return 0;
    }
    result.lines.forEach((line) => process.stdout.write(line + '\n'));
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { dispatch, run, ROUTES };
