'use strict';

const fs = require('fs');
const { readCommand, boundedInteger } = require('./lexer');
const { createOperationEngine } = require('./ops');
const { leaderboard } = require('./search');
const { summarize, formatReport } = require('./metrics');

const engine = createOperationEngine();

function fail(code) {
  return `ERR ${code}`;
}

function mutationLine(command, qid) {
  return `OK ${command} id=${qid} total=${engine.registry.count()}`;
}

function handleLeaderboard(fields) {
  if (fields.length !== 1) return [fail('SYNTAX')];
  const limit = boundedInteger(fields[0], 1, 100);
  if (limit === null) return [fail('ARG')];
  const rows = leaderboard(engine.registry, limit);
  const lines = [`LEADERBOARD count=${rows.length}`];
  for (let index = 0; index < rows.length; index += 1) {
    const quest = rows[index];
    lines.push(`ROW rank=${index + 1} id=${quest.qid} ` +
               `score=${quest.score()} tier=${quest.tier()}`);
  }
  return lines;
}

function dispatch(command, fields) {
  if (command === 'EXIT' || command === 'QUIT') {
    return { lines: fields.length ? [fail('ARG')] : [], stop: true };
  }
  if (command === 'REGISTER') {
    const result = engine.register(fields);
    return { lines: result.ok ? [mutationLine('REGISTER', fields[0])] : [fail(result.code)],
             stop: false };
  }
  if (command === 'UPDATE') {
    const result = engine.update(fields);
    return { lines: result.ok ? [mutationLine('UPDATE', fields[0])] : [fail(result.code)],
             stop: false };
  }
  if (command === 'REMOVE') {
    const result = engine.remove(fields);
    return { lines: result.ok ? [mutationLine('REMOVE', fields[0])] : [fail(result.code)],
             stop: false };
  }
  if (command === 'EVAL') {
    const result = engine.evaluate(fields);
    if (!result.ok) return { lines: [fail(result.code)], stop: false };
    const quest = result.quest;
    return { lines: [`EVAL ${quest.qid} score=${quest.score()} tier=${quest.tier()} ` +
                     `advice=${quest.advice()} alert=${result.alert ? 'YES' : 'NO'}`],
             stop: false };
  }
  if (command === 'ROLLBACK') {
    const result = engine.rollback(fields);
    if (!result.ok) return { lines: [fail(result.code)], stop: false };
    return { lines: [`OK ROLLBACK undone=${result.undone} ` +
                     `quests=${engine.registry.count()}`], stop: false };
  }
  if (command === 'LEADERBOARD') {
    return { lines: handleLeaderboard(fields), stop: false };
  }
  if (command === 'REPORT') {
    const lines = fields.length ? [fail('SYNTAX')]
      : [formatReport(summarize(engine.registry))];
    return { lines, stop: false };
  }
  return { lines: [fail('UNKNOWN')], stop: false };
}

function run() {
  const lines = fs.readFileSync(0, 'utf8').split(/\r?\n/);
  let position = 0;
  while (position < lines.length) {
    const parsed = readCommand(lines[position]);
    position += 1;
    if (parsed === null) continue;
    const outcome = dispatch(parsed.command, parsed.fields);
    for (const line of outcome.lines) {
      console.log(line);
    }
    if (outcome.stop) break;
  }
}

if (require.main === module) {
  run();
}
