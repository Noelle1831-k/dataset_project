'use strict';

const fs = require('fs');
const lexer = require('./lexer');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { createEngine } = require('./ops');
const search = require('./search');

function dispatch(engine, registry, command, rest) {
  if (command === 'REGISTER') {
    return engine.register(rest);
  }
  if (command === 'LINE') {
    return engine.addLine(rest);
  }
  if (command === 'UPDATE') {
    return engine.update(rest);
  }
  if (command === 'REMOVE') {
    return engine.remove(rest);
  }
  if (command === 'REPORT') {
    return engine.report(rest);
  }
  if (command === 'ROLLBACK') {
    return engine.rollback(rest);
  }
  if (command === 'LEADERBOARD') {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    return search.leaderboard(registry, pairs);
  }
  return ['ERR UNKNOWN_COMMAND'];
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const source = text.split('\n');
  for (let index = 0; index < source.length; index += 1) {
    const parsed = lexer.splitCommand(source[index]);
    if (parsed.command === null) {
      continue;
    }
    if (parsed.command === 'EXIT' || parsed.command === 'QUIT') {
      break;
    }
    let output;
    try {
      output = dispatch(engine, registry, parsed.command, parsed.rest);
    } catch (err) {
      output = ['ERR ' + (err.code || err.message)];
    }
    for (let lineIndex = 0; lineIndex < output.length; lineIndex += 1) {
      console.log(output[lineIndex]);
    }
  }
}

function main() {
  run(fs.readFileSync(0, 'utf8'));
}

main();

module.exports = { dispatch, run, main };
