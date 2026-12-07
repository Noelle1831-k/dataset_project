// Table-driven command router and the stdin -> stdout CLI loop.
'use strict';

const fs = require('fs');
const lexer = require('./lexer');
const registry = require('./registry');
const journal = require('./journal');
const ops = require('./ops');
const search = require('./search');
const metrics = require('./metrics');

const STOP_WORDS = new Set(['EXIT', 'QUIT', 'EOF']);
const BAD_SYNTAX = ['ERR BAD_SYNTAX'];

function handleFilter(reg, tokens) {
  if (tokens.length !== 3) return BAD_SYNTAX;
  const minTop = lexer.decodeBounded(tokens[1], 0, 400);
  const minGrip = lexer.decodeBounded(tokens[2], 0, 100);
  if (minTop === null || minGrip === null) return ['ERR BAD_ARG'];
  return search.renderFilter(reg.allCars(), minTop, minGrip);
}

function handleBoard(reg, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) return BAD_SYNTAX;
  const race = reg.getRace(tokens[1]);
  if (race === null) return ['ERR NOT_FOUND'];
  let limit = null;
  if (tokens.length === 3) {
    limit = lexer.decodeBounded(tokens[2], 1, 64);
    if (limit === null) return ['ERR BAD_ARG'];
  }
  return search.renderBoard(race, limit);
}

function handleStats(reg, tokens) {
  if (tokens.length !== 2) return BAD_SYNTAX;
  return metrics.renderStats(reg.getRace(tokens[1]));
}

function dispatch(reg, jrn, tokens) {
  const verb = tokens[0].toUpperCase();
  if (verb === 'REGISTER') return ops.opRegister(reg, tokens);
  if (verb === 'RACE') return ops.opRace(reg, tokens);
  if (verb === 'SHIFT') return ops.opShift(reg, jrn, tokens);
  if (verb === 'ROLLBACK') return ops.opRollback(reg, jrn, tokens);
  if (verb === 'FILTER') return handleFilter(reg, tokens);
  if (verb === 'LEADERBOARD') return handleBoard(reg, tokens);
  if (verb === 'STATS') return handleStats(reg, tokens);
  return BAD_SYNTAX;
}

function run(text) {
  const reg = registry.createRegistry();
  const jrn = journal.createJournal();
  const lines = text.split('\n');
  const output = [];
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) continue;
    if (STOP_WORDS.has(tokens[0].toUpperCase())) break;
    let reply;
    try {
      reply = dispatch(reg, jrn, tokens);
    } catch (caught) {
      reply = BAD_SYNTAX;
    }
    for (const line of reply) output.push(line);
  }
  if (output.length > 0) process.stdout.write(output.join('\n') + '\n');
  return 0;
}

function main() {
  const text = fs.readFileSync(0, 'utf8');
  return run(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, dispatch, handleFilter, handleBoard, handleStats };
