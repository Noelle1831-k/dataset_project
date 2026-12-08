"use strict";

const fs = require("fs");
const { LexError, tokenize, parseKeyValues, parseIntStrict, isTrackId } = require("./lexer");
const { STYLES } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { computeStats, formatReport, renderSpark } = require("./metrics");
const { filterTracks, leaderboard } = require("./search");

function dispatch(command, argv, engine, registry) {
  if (command === "EXIT" || command === "QUIT") {
    if (argv.length > 0) throw new LexError("SYNTAX", "exit takes no args");
    return null;
  }
  if (command === "LOAD") {
    const args = parseKeyValues(argv, ["id", "bpm", "bars", "style"],
      ["id", "bpm", "bars", "style"]);
    return engine.load(args);
  }
  if (command === "SET") {
    const args = parseKeyValues(argv, ["id", "bar", "bpm"], ["id", "bar", "bpm"]);
    return engine.setTempo(args);
  }
  if (command === "ROLLBACK") {
    const args = parseKeyValues(argv, ["id"], ["id"]);
    return engine.rollback(args);
  }
  if (command === "REPORT") {
    const args = parseKeyValues(argv, ["id"], ["id"]);
    if (!isTrackId(args.id)) throw new LexError("BAD_ARG", "bad id");
    const track = registry.get(args.id);
    if (track === undefined) throw new LexError("NOT_FOUND", "missing track");
    return formatReport(track, computeStats(track));
  }
  if (command === "VISUALIZE") {
    const args = parseKeyValues(argv, ["id", "mode", "width"], ["id", "mode", "width"]);
    if (!isTrackId(args.id)) throw new LexError("BAD_ARG", "bad id");
    const track = registry.get(args.id);
    if (track === undefined) throw new LexError("NOT_FOUND", "missing track");
    if (!STYLES.includes(args.mode)) throw new LexError("BAD_ARG", "bad mode");
    const width = parseIntStrict(args.width, 8, 64);
    const stats = computeStats(track);
    const header = `VISUAL id=${track.trackId} mode=${args.mode} width=${width} peak=${stats.peak}`;
    return `${header}\nSPARK ${renderSpark(track, args.mode, width)}`;
  }
  if (command === "FILTER") {
    const args = parseKeyValues(argv, ["min_bpm", "max_bpm", "style"],
      ["min_bpm", "max_bpm"]);
    const minimum = parseIntStrict(args.min_bpm, 20, 300);
    const maximum = parseIntStrict(args.max_bpm, 20, 300);
    if (minimum > maximum) throw new LexError("BAD_ARG", "inverted range");
    if (args.style !== undefined && !STYLES.includes(args.style)) {
      throw new LexError("BAD_ARG", "bad style");
    }
    return filterTracks(registry, minimum, maximum, args.style);
  }
  if (command === "LEADERBOARD") {
    const args = parseKeyValues(argv, ["metric", "k"], ["metric", "k"]);
    if (!["mean", "peak", "variance"].includes(args.metric)) {
      throw new LexError("BAD_ARG", "bad metric");
    }
    return leaderboard(registry, args.metric, parseIntStrict(args.k, 1, 10));
  }
  throw new LexError("SYNTAX", "unknown command");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const data = fs.readFileSync(0, "utf8");
  const inputs = data.split("\n");
  for (let lineNumber = 0; lineNumber < inputs.length; lineNumber += 1) {
    const line = inputs[lineNumber].trim();
    if (!line) continue;
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const command = tokens[0];
    const argv = tokens.slice(1);
    try {
      const response = dispatch(command, argv, engine, registry);
      if (response === null) break;
      process.stdout.write(response + "\n");
    } catch (error) {
      if (error instanceof LexError) {
        process.stdout.write(`ERR ${error.code}\n`);
      } else {
        process.stdout.write("ERR BAD_ARG\n");
      }
    }
  }
}

main();
