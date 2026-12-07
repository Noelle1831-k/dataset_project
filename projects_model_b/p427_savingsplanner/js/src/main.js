'use strict';

const fs = require('fs');
const { ProtocolError, tokenize } = require('./lexer');
const { createEngine } = require('./ops');

const TERMINATORS = ['EXIT', 'QUIT'];

function route(engine, line) {
  let parsed;
  try {
    parsed = tokenize(line);
  } catch (err) {
    if (err instanceof ProtocolError) {
      return { ok: false, code: err.code, lines: [], stop: false };
    }
    throw err;
  }
  if (TERMINATORS.includes(parsed.verb)) {
    return { ok: true, code: '', lines: [], stop: true };
  }
  return engine.handle(parsed.verb, parsed.fields);
}

function run(source) {
  const engine = createEngine();
  const out = [];
  for (const raw of source.split('\n')) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const result = route(engine, line);
    if (!result.ok) {
      out.push(`ERR ${result.code}`);
      continue;
    }
    for (const text of result.lines) {
      out.push(text);
    }
    if (result.stop) {
      break;
    }
  }
  return out;
}

function main() {
  const source = fs.readFileSync(0, 'utf8');
  const lines = run(source);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join('\n')}\n`);
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { run, route, main, TERMINATORS };
