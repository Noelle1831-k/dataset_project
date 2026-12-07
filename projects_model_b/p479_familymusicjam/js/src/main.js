"use strict";

// stdin -> stdout router for the FamilyMusicJam engine.

const fs = require("fs");
const domain = require("./domain");
const journalModule = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

const STOP_WORDS = ["EXIT", "QUIT"];

function fail(code) {
  return { lines: [], error: code };
}

function handleFilter(args, registry) {
  const instrument = domain.validInstrument(args.instrument);
  if (instrument === null) {
    return fail("BAD_ARG");
  }
  let minLevel = null;
  if (args.minlevel !== undefined) {
    const level = lexer.toInt(args.minlevel, domain.LEVEL_MIN, domain.LEVEL_MAX);
    if (level.error !== null) {
      return fail(level.error);
    }
    minLevel = level.value;
  }
  let maxTempo = null;
  if (args.maxtempo !== undefined) {
    const tempo = lexer.toInt(args.maxtempo, domain.TEMPO_MIN, domain.TEMPO_MAX);
    if (tempo.error !== null) {
      return fail(tempo.error);
    }
    maxTempo = tempo.value;
  }
  const mode = args.sort === undefined ? "score" : args.sort.toLowerCase();
  if (domain.SORT_KEYS.indexOf(mode) === -1) {
    return fail("BAD_ARG");
  }
  const rows = search.filterTracks(registry.allTracks(), instrument, minLevel, maxTempo, mode);
  return { lines: metrics.renderFilter(rows), error: null };
}

function handleLeaderboard(args, registry) {
  const limit = lexer.toInt(args.k, 1, 1000000000);
  if (limit.error !== null) {
    return fail(limit.error);
  }
  const rows = search.topK(registry.allTracks(), limit.value);
  if (rows.length === 0) {
    return fail("EMPTY");
  }
  return { lines: metrics.renderLeaderboard(rows), error: null };
}

function handleInspect(args, registry) {
  const track = registry.lookup(args.id);
  if (track === null) {
    return fail("NOT_FOUND");
  }
  return { lines: [metrics.renderTrack(track)], error: null };
}

function dispatch(cmd, args, engine, registry, journal) {
  switch (cmd) {
    case "REGISTER":
      return engine.register(args);
    case "UPDATE":
      return engine.update(args);
    case "REMOVE":
      return engine.remove(args);
    case "ROLLBACK":
      return engine.rollback(args);
    case "FILTER":
      return handleFilter(args, registry);
    case "LEADERBOARD":
      return handleLeaderboard(args, registry);
    case "INSPECT":
      return handleInspect(args, registry);
    case "REPORT":
      return metrics.renderReport(registry, journal);
    default:
      return fail("UNKNOWN_CMD");
  }
}

function run(input) {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = ops.createOperationEngine(registry, journal);
  const output = [];
  const rows = String(input).split(/\r?\n/);
  for (let i = 0; i < rows.length; i += 1) {
    const parsed = lexer.splitLine(rows[i]);
    if (parsed.error !== null) {
      output.push("ERR " + parsed.error);
      continue;
    }
    if (parsed.cmd === null) {
      continue;
    }
    if (STOP_WORDS.indexOf(parsed.cmd) !== -1) {
      if (parsed.tokens.length > 0) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    if (!Object.prototype.hasOwnProperty.call(lexer.ALLOWED, parsed.cmd)) {
      output.push("ERR UNKNOWN_CMD");
      continue;
    }
    const decoded = lexer.decodeArgs(parsed.tokens, lexer.ALLOWED[parsed.cmd], lexer.REQUIRED[parsed.cmd]);
    if (decoded.error !== null) {
      output.push("ERR " + decoded.error);
      continue;
    }
    const result = dispatch(parsed.cmd, decoded.args, engine, registry, journal);
    if (result.error !== null) {
      output.push("ERR " + result.error);
      continue;
    }
    for (let j = 0; j < result.lines.length; j += 1) {
      output.push(result.lines[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

main();

module.exports = { run, dispatch };
