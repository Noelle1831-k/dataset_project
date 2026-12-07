"use strict";

const fs = require("fs");
const { Fault, parseLine, intIn, requireKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterCars, leaderboard } = require("./search");
const { formatSummary, formatError } = require("./metrics");

function createRouter() {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);

  function route(command, args) {
    if (command === "REGISTER") {
      return { lines: engine.register(args), stop: false };
    }
    if (command === "TUNE") {
      return { lines: engine.tune(args), stop: false };
    }
    if (command === "RACE") {
      return { lines: engine.race(args), stop: false };
    }
    if (command === "ROLLBACK") {
      requireKeys(args, ["n"]);
      const steps = intIn(args.n, 1, 32);
      return { lines: journal.rollback(steps, repository), stop: false };
    }
    if (command === "FILTER") {
      return { lines: filterCars(repository, args), stop: false };
    }
    if (command === "LEADERBOARD") {
      requireKeys(args, ["k"], ["sort"]);
      const topK = intIn(args.k, 1, 10);
      const sortKey = Object.hasOwn(args, "sort") ? args.sort : "points";
      if (sortKey !== "points" && sortKey !== "best" && sortKey !== "races") {
        throw new Fault("ARG");
      }
      const lines = leaderboard(repository, topK, sortKey);
      lines.push(formatSummary(repository));
      return { lines, stop: false };
    }
    if (command === "EXIT") {
      requireKeys(args, []);
      return { lines: ["BYE"], stop: true };
    }
    throw new Fault("SYNTAX");
  }

  return { route };
}

function run() {
  const router = createRouter();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (parsed.command === null) {
        continue;
      }
      const outcome = router.route(parsed.command, parsed.args);
      for (const line of outcome.lines) {
        process.stdout.write(line + "\n");
      }
      if (outcome.stop) {
        break;
      }
    } catch (error) {
      const code = error instanceof Fault ? error.code : "INTERNAL";
      process.stdout.write(formatError(code) + "\n");
    }
  }
}

run();
