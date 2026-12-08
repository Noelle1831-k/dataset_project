"use strict";

const fs = require("fs");
const { boundedInt, checkKeys, decodeWord, metricName, tokenize } = require("./lexer");
const { computeReport, renderFilter, renderLeaderboard, renderReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { entryText, filterPlayers, leaderboard } = require("./search");

function createCli() {
  const engine = createOperationEngine();

  function handleFilter(args) {
    checkKeys(args, ["metric", "min", "limit", "sport"], ["metric"]);
    const metric = metricName(args);
    const minimum = boundedInt(args, "min", 0, 100, 0);
    const limit = boundedInt(args, "limit", 1, 50, 10);
    const sport = Object.prototype.hasOwnProperty.call(args, "sport")
      ? decodeWord(args.sport) : "*";
    const result = filterPlayers(engine.registry, metric, minimum, sport, limit);
    return renderFilter(metric, minimum, sport, limit, result.matched,
      entryText(result.players, metric));
  }

  function handleLeaderboard(args) {
    checkKeys(args, ["metric", "top"], ["metric", "top"]);
    const metric = metricName(args);
    const top = boundedInt(args, "top", 1, 20);
    const result = leaderboard(engine.registry, metric, top);
    return renderLeaderboard(metric, top, result.available,
      entryText(result.players, metric));
  }

  function handleReport(args) {
    checkKeys(args, ["player"], ["player"]);
    const name = decodeWord(args.player);
    const player = engine.registry.require(name);
    if (player === null) {
      const error = new Error("NOT_FOUND");
      error.code = "NOT_FOUND";
      throw error;
    }
    return renderReport(player, computeReport(player, engine.journal.depth(name)));
  }

  const routes = {
    REGISTER: engine.handleRegister,
    UPDATE: engine.handleUpdate,
    REMOVE: engine.handleRemove,
    ROLLBACK: engine.handleRollback,
    FILTER: handleFilter,
    LEADERBOARD: handleLeaderboard,
    REPORT: handleReport,
  };

  function dispatch(command, args) {
    if (command === "EXIT" || command === "QUIT") {
      checkKeys(args, []);
      return { ok: true, lines: ["OK EXIT"], stop: true };
    }
    const handler = routes[command];
    if (handler === undefined) {
      const error = new Error("SYNTAX");
      error.code = "SYNTAX";
      throw error;
    }
    return { ok: true, lines: [handler(args)], stop: false };
  }

  function processLine(line) {
    try {
      const parsed = tokenize(line);
      return dispatch(parsed.command, parsed.args);
    } catch (error) {
      const code = error && error.code ? error.code : "ARG";
      return { ok: false, lines: [`ERR ${code}`], stop: false };
    }
  }

  function run() {
    const input = fs.readFileSync(0, "utf8");
    const lines = input.split("\n");
    for (let index = 0; index < lines.length; index += 1) {
      if (lines[index].trim() === "") {
        continue;
      }
      const result = processLine(lines[index]);
      for (const output of result.lines) {
        console.log(output);
      }
      if (result.stop) {
        break;
      }
    }
  }

  return { run, processLine };
}

if (require.main === module) {
  createCli().run();
}

module.exports = { createCli };
