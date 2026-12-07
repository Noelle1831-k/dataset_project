'use strict';

const fs = require('fs');

const lexer = require('./lexer');
const metrics = require('./metrics');
const ops = require('./ops');
const registryModule = require('./registry');
const journalModule = require('./journal');
const search = require('./search');

const STOP_WORDS = ['EXIT', 'QUIT'];
const VERBS = ['CREATE', 'TRANSLATE', 'REVISE', 'LOCK', 'ROLLBACK',
  'FILTER', 'LEADERBOARD', 'REPORT'];

function handleReport(engine, fields) {
  lexer.hasOnly(fields, ['id']);
  if (Object.prototype.hasOwnProperty.call(fields, 'id')) {
    const pid = lexer.parseWord(fields.id);
    const project = engine.registry.get(pid);
    if (project === undefined) throw new lexer.LexError('NOTFOUND');
    return [metrics.renderProject(project)];
  }
  return [metrics.renderTotals(engine.registry)];
}

function dispatch(engine, verb, fields) {
  if (verb === 'CREATE') return engine.create(fields);
  if (verb === 'TRANSLATE') return engine.translate(fields);
  if (verb === 'REVISE') return engine.revise(fields);
  if (verb === 'LOCK') return engine.lock(fields);
  if (verb === 'ROLLBACK') return engine.rollback(fields);
  if (verb === 'FILTER') return search.filterProjects(engine.registry, fields);
  if (verb === 'LEADERBOARD') return search.leaderboard(engine.registry, fields);
  if (verb === 'REPORT') return handleReport(engine, fields);
  throw new lexer.LexError('SYNTAX');
}

function run(text) {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = ops.createEngine(registry, journal);
  for (const raw of text.split('\n')) {
    const line = raw.trim();
    if (line === '') continue;
    try {
      const { verb, fields } = lexer.parseLine(line);
      if (STOP_WORDS.includes(verb)) break;
      if (!VERBS.includes(verb)) throw new lexer.LexError('SYNTAX');
      for (const out of dispatch(engine, verb, fields)) console.log(out);
    } catch (err) {
      const code = err && err.code ? err.code : 'SYNTAX';
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, 'utf8');
  return run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, dispatch, handleReport, VERBS };
