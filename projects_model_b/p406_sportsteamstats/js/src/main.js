"use strict";

const fs = require("fs");
const metrics = require("./metrics");
const search = require("./search");
const {
  LexError, parseIdText, parseInteger, parsePairs,
  splitCommand, validateKeys,
} = require("./lexer");
const { createOperationEngine } = require("./ops");

function handleCommand(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (args.length > 0) throw new LexError("ARG");
    return { lines: [], stop: true };
  }
  const pairs = parsePairs(args);
  if (command === "REGISTER") return { lines: engine.register(pairs), stop: false };
  if (command === "RECORD") return { lines: engine.record(pairs), stop: false };
  if (command === "UPDATE") return { lines: engine.update(pairs), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(pairs), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(pairs), stop: false };
  if (command === "REPORT") {
    validateKeys(pairs, [], ["team"]);
    if (pairs.team !== undefined) {
      const teamId = parseIdText(pairs.team);
      const team = engine.registry.get(teamId);
      if (team === undefined) throw new LexError("NOT_FOUND");
      return { lines: [metrics.renderTeam(metrics.aggregate(team))], stop: false };
    }
    return { lines: metrics.renderAll(engine.registry), stop: false };
  }
  if (command === "RANK") {
    validateKeys(pairs, ["metric"], ["top", "min_games", "min_possession"]);
    const metric = pairs.metric.toLowerCase();
    if (!Object.prototype.hasOwnProperty.call(search.METRICS, metric)) {
      throw new LexError("ARG");
    }
    const top = parseInteger(pairs.top === undefined ? "10" : pairs.top, 1, 100);
    const minGames = parseInteger(pairs.min_games === undefined ? "0" : pairs.min_games, 0, 999);
    const minPossession = parseInteger(
      pairs.min_possession === undefined ? "0" : pairs.min_possession, 0, 100);
    const rows = search.rankTeams(engine.registry, metric, top, minGames, minPossession);
    return { lines: metrics.renderRank(metric, rows), stop: false };
  }
  throw new LexError("UNKNOWN_CMD");
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const parsed = splitCommand(raw);
    if (parsed === null) continue;
    try {
      const result = handleCommand(engine, parsed.command, parsed.args);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof LexError) console.log("ERR " + error.code);
      else console.log("ERR INTERNAL");
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleCommand, main };
