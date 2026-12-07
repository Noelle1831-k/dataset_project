'use strict';
// ScheduleSync stdin-to-stdout command loop.
const fs = require('fs');
const { splitTokens, parsePairs } = require('./lexer');
const { createEngine } = require('./ops');

function runStream(text) {
  const engine = createEngine();
  const rawLines = text.split(/\r?\n/);
  for (const rawLine of rawLines) {
    const tokens = splitTokens(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0];
    if (command === 'EXIT' || command === 'QUIT') {
      break;
    }
    const pairs = parsePairs(tokens.slice(1));
    if (pairs === null) {
      process.stdout.write('ERR SYNTAX\n');
      continue;
    }
    try {
      const outcome = engine.handle(command, pairs);
      for (const line of outcome.lines) {
        process.stdout.write(line + '\n');
      }
    } catch (_error) {
      process.stdout.write('ERR INTERNAL\n');
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, 'utf8');
  return runStream(input);
}

process.exitCode = main();

module.exports = { runStream };
