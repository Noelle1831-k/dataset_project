"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { parseLine, protocolError } = require("./lexer");
const { createMetricsCalculator } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterTargets, leaderboard } = require("./search");

function createGuild() {
  const repository = createRegistry();
  const journal = createJournal();
  const ops = createOperationEngine(repository, journal);
  const metrics = createMetricsCalculator(repository, journal);

  return {
    dispatch(command, args) {
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(args).length > 0) {
          throw protocolError("BAD_ARG");
        }
        return { lines: [], stop: true };
      }
      switch (command) {
        case "REGISTER":
          return { lines: ops.register(args), stop: false };
        case "HUNT":
          return { lines: ops.hunt(args), stop: false };
        case "CRAFT":
          return { lines: ops.craft(args), stop: false };
        case "ROLLBACK":
          return { lines: ops.rollback(args), stop: false };
        case "FILTER":
          return { lines: filterTargets(repository, args), stop: false };
        case "LEADERBOARD":
          return { lines: leaderboard(repository, args), stop: false };
        case "REPORT":
          return { lines: metrics.report(args), stop: false };
        default:
          throw protocolError("UNKNOWN_CMD");
      }
    },

    run(text) {
      const lines = text.split(/\r?\n/);
      for (const rawLine of lines) {
        try {
          const parsed = parseLine(rawLine);
          if (parsed === null) {
            continue;
          }
          const result = this.dispatch(parsed.command, parsed.args);
          for (const line of result.lines) {
            console.log(line);
          }
          if (result.stop) {
            return;
          }
        } catch (error) {
          if (error && typeof error.code === "string") {
            console.log(`ERR ${error.code}`);
          } else {
            console.log("ERR INTERNAL");
          }
        }
      }
    },
  };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  createGuild().run(input);
}

main();
