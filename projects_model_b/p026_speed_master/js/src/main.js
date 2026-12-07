"use strict";

// Table-driven command router and stdin/stdout CLI loop.
const { readFileSync } = require("fs");
const { ProtocolError, splitPairs, parseIntStrict, parseId, requireKeys, bounded } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const K_LIMIT = [1, 50];
const STEPS_LIMIT = [1, 100];

function handleRank(pairs, registry) {
  // Validate RANK arguments and build the leaderboard slice.
  const [trackRaw, kRaw] = requireKeys(pairs, ["track", "k"]);
  const trackId = parseId(trackRaw);
  if (!registry.hasTrack(trackId)) {
    throw new ProtocolError("NOT_FOUND");
  }
  const limit = bounded(parseIntStrict(kRaw), K_LIMIT[0], K_LIMIT[1]);
  const entries = search.rank(registry, trackId, limit);
  if (entries.length === 0) {
    throw new ProtocolError("EMPTY");
  }
  return search.formatRank(entries, registry, trackId);
}

function handleReport(pairs, registry) {
  // Validate REPORT and delegate the rollup.
  requireKeys(pairs, []);
  if (registry.counts().laps === 0) {
    throw new ProtocolError("EMPTY");
  }
  return metrics.formatReport(registry);
}

function handleRollback(pairs, ops) {
  // Rewind the journal and restore the surviving snapshot.
  const [stepsRaw] = requireKeys(pairs, ["steps"]);
  const steps = bounded(parseIntStrict(stepsRaw), STEPS_LIMIT[0], STEPS_LIMIT[1]);
  if (steps > ops.journal.depth()) {
    throw new ProtocolError("RANGE");
  }
  const saved = ops.journal.target(steps);
  ops.journal.rewind(steps);
  ops.registry.restore(saved);
  const counts = ops.registry.counts();
  return ["ROLLBACK steps=" + steps + " cars=" + counts.cars + " tracks=" + counts.tracks + " laps=" + counts.laps];
}

function dispatch(command, pairs, ops) {
  // Route one decoded command to its handler.
  if (command === "REGISTER") {
    return ops.register(pairs);
  }
  if (command === "TRACK") {
    return ops.track(pairs);
  }
  if (command === "LAP") {
    return ops.lap(pairs);
  }
  if (command === "FORM") {
    return ops.form(pairs);
  }
  if (command === "RANK") {
    return handleRank(pairs, ops.registry);
  }
  if (command === "REPORT") {
    return handleReport(pairs, ops.registry);
  }
  if (command === "ROLLBACK") {
    return handleRollback(pairs, ops);
  }
  throw new ProtocolError("BAD_SYNTAX");
}

function handleLine(raw, ops) {
  // Decode one line, converting protocol failures into ERR output.
  const trimmed = raw.trim();
  if (trimmed.length === 0) {
    return { lines: [], stop: false };
  }
  try {
    const decoded = splitPairs(trimmed);
    if (decoded.command === "EXIT" || decoded.command === "QUIT") {
      return { lines: [], stop: true };
    }
    return { lines: dispatch(decoded.command, decoded.pairs, ops), stop: false };
  } catch (error) {
    if (error instanceof ProtocolError) {
      return { lines: ["ERR " + error.code], stop: false };
    }
    throw error;
  }
}

function run(text) {
  // Consume the stdin protocol until EXIT, QUIT or EOF.
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  ops.registry = registry;
  ops.journal = journal;
  const output = [];
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const result = handleLine(lines[index], ops);
    for (let slot = 0; slot < result.lines.length; slot += 1) {
      output.push(result.lines[slot]);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length === 0) {
    return "";
  }
  return output.join("\n") + "\n";
}

function main() {
  // Entry point for the Speed Master engine.
  const input = readFileSync(0, "utf8");
  process.stdout.write(run(input));
  return 0;
}

main();

module.exports = { run, handleLine, dispatch };
