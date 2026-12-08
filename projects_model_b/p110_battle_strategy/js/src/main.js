'use strict';

const fs = require('fs');
const { makeError, splitLine, decodeInt, decodeEnum, parsePairs } = require('./lexer');
const { SIDES, MAX_UNITS } = require('./domain');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { createEngine } = require('./ops');
const { filterUnits, topK } = require('./search');
const { boardDigest, renderUnits } = require('./metrics');

const REPORT_KEYS = ['id', 'side', 'zone', 'top'];
const STOP_WORDS = ['EXIT', 'QUIT'];

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function report(args) {
    if (!registry.initialized()) {
      throw makeError('STATE');
    }
    if (args.length === 0) {
      return boardDigest(registry);
    }
    const fields = parsePairs(args, REPORT_KEYS);
    const uid = fields.id;
    const side = fields.side === undefined ? undefined : decodeEnum(fields.side, SIDES);
    const zone = fields.zone === undefined
      ? undefined : decodeInt(fields.zone, 1, registry.state.zones);
    const limit = fields.top === undefined ? undefined : decodeInt(fields.top, 1, MAX_UNITS);
    if (uid !== undefined) {
      registry.requireUnit(uid);
    }
    const rows = topK(filterUnits(registry.activeUnits(), side, zone, uid), limit);
    return renderUnits(rows);
  }

  const handlers = {
    INIT: engine.initialize,
    DEPLOY: engine.deploy,
    MOVE: engine.move,
    STRIKE: engine.strike,
    ADVANCE: engine.advance,
    UNDO: engine.undo,
    REPORT: report,
  };

  function runLine(line) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const head = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (STOP_WORDS.indexOf(head) !== -1) {
      if (args.length > 0) {
        throw makeError('SYNTAX');
      }
      return { lines: [], stop: true };
    }
    const handler = handlers[head];
    if (handler === undefined) {
      throw makeError('SYNTAX');
    }
    return { lines: handler(args), stop: false };
  }

  return { registry, journal, engine, report, runLine };
}

function main() {
  const cli = createCli();
  const raw = fs.readFileSync(0, 'utf8');
  const rows = raw.split('\n');
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    let result;
    try {
      result = cli.runLine(rows[i]);
    } catch (err) {
      if (err && err.code) {
        out.push('ERR ' + err.code);
        continue;
      }
      throw err;
    }
    result.lines.forEach((text) => out.push(text));
    if (result.stop) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join('\n') + '\n');
  }
  return 0;
}

main();
module.exports = { createCli, main };
