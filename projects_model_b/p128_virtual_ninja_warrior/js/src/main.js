'use strict';

const readline = require('readline');
const { LexError, tokenizeLine, parseInteger, parseStatus } = require('./lexer');
const { evaluateMetrics } = require('./metrics');
const { createOperationEngine } = require('./ops');
const { filterRoster, leaderboard } = require('./search');

function structured(lines, stop) {
  return { ok: true, lines, stop: Boolean(stop) };
}

function dispatch(engine, rawLine) {
  const tokens = tokenizeLine(rawLine);
  if (tokens.length === 0) {
    return structured([], false);
  }

  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);

  if (command === 'EXIT' || command === 'QUIT') {
    return structured([], true);
  }

  try {
    let result;
    if (command === 'REGISTER') {
      result = engine.register(args);
    } else if (command === 'UPDATE') {
      result = engine.update(args);
    } else if (command === 'REMOVE') {
      result = engine.remove(args);
    } else if (command === 'MOVE') {
      result = engine.move(args);
    } else if (command === 'ROLLBACK') {
      result = engine.rollback(args);
    } else if (command === 'FILTER') {
      if (args.length !== 2) {
        throw new LexError('ARGS');
      }
      const minimum = parseInteger(args[0], 0, 1000000000);
      const wantedStatus = parseStatus(args[1]);
      result = filterRoster(engine.registry, minimum, wantedStatus);
    } else if (command === 'RANK') {
      if (args.length !== 1) {
        throw new LexError('ARGS');
      }
      const limit = parseInteger(args[0], 1, 1000);
      result = leaderboard(engine.registry, limit);
    } else if (command === 'REPORT') {
      if (args.length !== 0) {
        throw new LexError('ARGS');
      }
      result = evaluateMetrics(engine.registry);
    } else {
      throw new LexError('UNKNOWN_CMD');
    }
    return { ok: result.ok, lines: result.lines, stop: false };
  } catch (error) {
    if (error instanceof LexError) {
      return { ok: false, lines: [`ERR ${error.code}`], stop: false };
    }
    throw error;
  }
}

function run() {
  const engine = createOperationEngine();
  let stopped = false;
  const input = readline.createInterface({
    input: process.stdin,
    crlfDelay: Infinity,
  });

  input.on('line', (rawLine) => {
    if (stopped) {
      return;
    }
    if (String(rawLine).trim() === '') {
      return;
    }
    const outcome = dispatch(engine, rawLine);
    for (const line of outcome.lines) {
      process.stdout.write(`${line}\n`);
    }
    if (outcome.stop) {
      stopped = true;
      input.close();
    }
  });

  input.on('close', () => {
    process.exitCode = 0;
  });
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, run, structured };
