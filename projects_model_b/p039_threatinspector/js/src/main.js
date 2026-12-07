"use strict";

const fs = require("fs");
const { parseLine, enforceArity } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterRecords, leaderboard } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(engine, command, args) {
  switch (command) {
    case "REGISTER":
      return { lines: engine.register(args), stop: false };
    case "UPDATE":
      return { lines: engine.update(args), stop: false };
    case "REMOVE":
      return { lines: engine.remove(args), stop: false };
    case "ROLLBACK":
      return { lines: engine.rollback(args), stop: false };
    case "FILTER":
      return { lines: filterRecords(engine.registry, args), stop: false };
    case "LEADERBOARD":
      return { lines: leaderboard(engine.registry, args), stop: false };
    case "REPORT":
      enforceArity(command, args);
      return { lines: evaluateMetrics(engine.registry).render(), stop: false };
    case "EXIT":
    case "QUIT":
      enforceArity(command, args);
      return { lines: [], stop: true };
    default:
      return { lines: ["ERR UNKNOWN"], stop: false };
  }
}

function run(text) {
  const engine = createOperationEngine();
  const inputLines = text.split(/\r?\n/);
  for (const raw of inputLines) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) continue;
      const result = dispatch(engine, parsed.command, parsed.args);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "INTERNAL";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

process.exitCode = main();
