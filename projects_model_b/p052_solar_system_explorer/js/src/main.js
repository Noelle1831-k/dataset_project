'use strict';

const fs = require('fs');
const { BODIES } = require('./domain');
const { ParseError, allowOnly, intArg, missionId, textArg, tokenize } = require('./lexer');
const { OpError, createOperationEngine } = require('./ops');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { filterMissions, rankMissions } = require('./search');
const { summarize, renderSummary, renderMission, renderRank } = require('./metrics');

function handleReport(registry, options) {
  allowOnly(options, ['id', 'sort', 'order', 'top', 'body']);
  const sortKey = textArg({ sort: options.sort === undefined ? 'SCIENCE' : options.sort }, 'sort',
    ['SCIENCE', 'FUEL', 'HULL', 'ID'], 7);
  const order = textArg({ order: options.order === undefined ? 'DESC' : options.order }, 'order',
    ['ASC', 'DESC'], 4);
  const top = intArg(options, 'top', 1, 50, 3);
  const body = options.body === undefined ? null : textArg(options, 'body', Object.keys(BODIES), 10);
  if (options.id !== undefined) {
    const mission = registry.get(missionId(options));
    if (mission === undefined) throw new OpError('NOT_FOUND');
    return [renderMission(mission)];
  }
  const selected = filterMissions(registry.all(), body);
  const lines = [renderSummary(summarize(selected))];
  const ranked = rankMissions(selected, sortKey, order === 'DESC', top);
  for (let index = 0; index < ranked.length; index += 1) {
    lines.push(renderRank(index + 1, ranked[index]));
  }
  return lines;
}

function dispatch(command, options, engine, registry, journal) {
  if (command === 'EXIT' || command === 'QUIT') {
    allowOnly(options, []);
    return { stop: true, lines: [] };
  }
  if (command === 'INIT') return { stop: false, lines: engine.init(options) };
  if (command === 'MOVE') return { stop: false, lines: engine.move(options) };
  if (command === 'SCAN') return { stop: false, lines: engine.scan(options) };
  if (command === 'UPGRADE') return { stop: false, lines: engine.upgrade(options) };
  if (command === 'REPORT') return { stop: false, lines: handleReport(registry, options) };
  if (command === 'ROLLBACK') {
    allowOnly(options, ['n']);
    const steps = intArg(options, 'n', 1, 100);
    if (!journal.canRollback(steps)) throw new OpError('ROLLBACK');
    journal.rollback(registry, steps);
    return { stop: false, lines: [`OK ROLLBACK n=${steps} depth=${journal.depth()} missions=${registry.count()}`] };
  }
  throw new ParseError('SYNTAX');
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, 'utf8');
  for (const raw of input.split(/\r?\n/)) {
    if (raw.trim() === '') continue;
    try {
      const parsed = tokenize(raw);
      if (parsed.command === '') continue;
      const result = dispatch(parsed.command, parsed.options, engine, registry, journal);
      if (result.stop) return;
      for (const line of result.lines) console.log(line);
    } catch (error) {
      if (error instanceof ParseError || error instanceof OpError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log('ERR STATE');
      }
    }
  }
}

run();
