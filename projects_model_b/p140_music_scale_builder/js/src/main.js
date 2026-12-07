// CommonJS CLI router and stdin/stdout loop.
"use strict";

const fs = require("fs");
const { tokenizeLine, splitFields, requireKeys, bounded, validToken } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterPitches, formatPitches, leaderboardLines } = require("./search");
const { reportLine, inspectLine } = require("./metrics");

function runFilter(registry, tokens) {
  const parsed = splitFields(tokens);
  if (!requireKeys(parsed.fields, [], ["id", "min", "max"])) {
    return ["ERR BAD_ARGS"];
  }
  const sid = parsed.fields.id;
  if (!validToken(sid, 16)) {
    return ["ERR BAD_VALUE"];
  }
  const low = bounded(parsed.fields.min === undefined ? "0" : parsed.fields.min, 0, 127);
  const high = bounded(parsed.fields.max === undefined ? "127" : parsed.fields.max, 0, 127);
  if (low === null || high === null || low > high) {
    return ["ERR BAD_VALUE"];
  }
  const scale = registry.get(sid);
  if (scale === undefined) {
    return ["ERR NOT_FOUND id=" + sid];
  }
  const hits = filterPitches(scale, low, high);
  return ["FILTER id=" + sid + " count=" + hits.length + " pitches=" + formatPitches(hits)];
}

function runReport(registry, tokens) {
  const parsed = splitFields(tokens);
  if (!requireKeys(parsed.fields, ["id"])) {
    return ["ERR BAD_ARGS"];
  }
  const sid = parsed.fields.id;
  if (!validToken(sid, 16)) {
    return ["ERR BAD_VALUE"];
  }
  const scale = registry.get(sid);
  if (scale === undefined) {
    return ["ERR NOT_FOUND id=" + sid];
  }
  if (scale.pitches.size === 0) {
    return ["ERR EMPTY id=" + sid];
  }
  return [reportLine(scale)];
}

function runLeaderboard(registry, tokens) {
  const parsed = splitFields(tokens);
  if (!requireKeys(parsed.fields, [], ["limit"])) {
    return ["ERR BAD_ARGS"];
  }
  const raw = parsed.fields.limit === undefined ? "5" : parsed.fields.limit;
  const limit = bounded(raw, 1, 50);
  if (limit === null) {
    return ["ERR BAD_VALUE"];
  }
  return leaderboardLines(registry.values(), limit);
}

function runInspect(registry, tokens) {
  const parsed = splitFields(tokens);
  if (!requireKeys(parsed.fields, ["id"])) {
    return ["ERR BAD_ARGS"];
  }
  const sid = parsed.fields.id;
  if (!validToken(sid, 16)) {
    return ["ERR BAD_VALUE"];
  }
  const scale = registry.get(sid);
  if (scale === undefined) {
    return ["ERR NOT_FOUND id=" + sid];
  }
  return [inspectLine(scale)];
}

function dispatch(engine, command, tokens) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "DEFINE") {
    return { lines: [engine.define(tokens)], stop: false };
  }
  if (command === "ADD") {
    return { lines: [engine.add(tokens)], stop: false };
  }
  if (command === "REMOVE") {
    return { lines: [engine.remove(tokens)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: [engine.rollback(tokens)], stop: false };
  }
  if (command === "FILTER") {
    return { lines: runFilter(engine.registry, tokens), stop: false };
  }
  if (command === "REPORT") {
    return { lines: runReport(engine.registry, tokens), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: runLeaderboard(engine.registry, tokens), stop: false };
  }
  if (command === "INSPECT") {
    return { lines: runInspect(engine.registry, tokens), stop: false };
  }
  return { lines: ["ERR BAD_COMMAND cmd=" + command.toLowerCase()], stop: false };
}

function run() {
  const source = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  for (const raw of source.split(/\r?\n/)) {
    const tokens = tokenizeLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens[0].toUpperCase(), tokens.slice(1));
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { runFilter, runReport, runLeaderboard, runInspect, dispatch, run };
