"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearchService } = require("./search");
const { createMetricsCalculator, runReport } = require("./metrics");

function execute(command, params, engine, search, calculator, registry) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(params).length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: engine.register(params), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(params), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(params), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(params), stop: false };
  }
  if (command === "FILTER") {
    return { lines: search.filter(params), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: search.leaderboard(params), stop: false };
  }
  if (command === "REPORT") {
    return { lines: runReport(registry, calculator, params), stop: false };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const search = createSearchService(registry);
  const calculator = createMetricsCalculator();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const parsed = parseLine(raw);
    if (parsed.error) {
      output.push(parsed.error);
      continue;
    }
    if (!parsed.command) {
      continue;
    }
    const result = execute(parsed.command, parsed.params, engine, search, calculator, registry);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

if (require.main === module) {
  run();
}

module.exports = { execute, run };
