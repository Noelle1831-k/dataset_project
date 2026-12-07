'use strict';

const fs = require('fs');
const { LexError, splitLine, decodePairs, decodeId } = require('./lexer');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { createOperationEngine } = require('./ops');
const { query, leaderboard } = require('./search');
const { reportLines } = require('./metrics');

function dispatch(command, tokens, registry, engine) {
  if (command === 'QUIT' || command === 'EXIT') {
    if (tokens.length > 0) throw new LexError('SYNTAX');
    return { lines: [], stop: true };
  }
  const params = decodePairs(tokens);
  if (command === 'REGISTER') return { lines: engine.register(params), stop: false };
  if (command === 'TUNE') return { lines: engine.tune(params), stop: false };
  if (command === 'RUN') return { lines: engine.run(params), stop: false };
  if (command === 'QUERY') return { lines: query(registry, params), stop: false };
  if (command === 'LEADERBOARD') {
    return { lines: leaderboard(registry, params), stop: false };
  }
  if (command === 'ROLLBACK') return { lines: engine.rollback(params), stop: false };
  if (command === 'REPORT') {
    if (Object.keys(params).length !== 1 || !('id' in params)) {
      throw new LexError('BAD_KEY');
    }
    const id = decodeId(params.id);
    const car = registry.get(id);
    if (car === null) throw new LexError('UNKNOWN_ID');
    return { lines: reportLines(car, registry), stop: false };
  }
  throw new LexError('UNKNOWN_CMD');
}

function serve(text) {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createOperationEngine(registry, journal);
  const lines = [];
  for (const raw of text.split('\n')) {
    if (!raw.trim()) continue;
    try {
      const [command, tokens] = splitLine(raw);
      const outcome = dispatch(command, tokens, registry, engine);
      lines.push(...outcome.lines);
      if (outcome.stop) break;
    } catch (error) {
      if (error instanceof LexError) lines.push(`ERR ${error.code}`);
      else lines.push('ERR INTERNAL');
    }
  }
  return lines.length > 0 ? `${lines.join('\n')}\n` : '';
}

function main() {
  const text = fs.readFileSync(0, 'utf8');
  process.stdout.write(serve(text));
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { serve, dispatch };
