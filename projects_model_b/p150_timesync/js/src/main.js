"use strict";

const fs = require("fs");
const { parseInteger, tokenize } = require("./lexer");
const { compute, renderLeaderboard, renderReport, renderRows } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { filtered, leaderboard, parseFilters } = require("./search");

function printResult(result) {
  if (result.ok) {
    console.log(result.line);
  } else {
    console.log(result.error);
  }
}

function handle(tokens, engine) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    console.log("BYE");
    return true;
  }
  if (command === "REGISTER") {
    printResult(engine.register(args));
  } else if (command === "UPDATE") {
    printResult(engine.update(args));
  } else if (command === "REMOVE") {
    printResult(engine.remove(args));
  } else if (command === "ROLLBACK") {
    printResult(engine.rollback(args));
  } else if (command === "FILTER") {
    const spec = parseFilters(args);
    if (spec === null) {
      console.log("ERR ARG");
    } else {
      for (const line of renderRows(filtered(engine.registry.allTasks(), spec))) {
        console.log(line);
      }
    }
  } else if (command === "LEADERBOARD") {
    const limit = args.length === 1 ? parseInteger(args[0]) : null;
    if (args.length !== 1) {
      console.log("ERR SYNTAX");
    } else if (limit === null || limit < 0 || limit > 100) {
      console.log("ERR ARG");
    } else {
      const ranked = leaderboard(engine.registry.allTasks(), limit);
      for (const line of renderLeaderboard(ranked)) console.log(line);
    }
  } else if (command === "REPORT") {
    if (args.length !== 0) {
      console.log("ERR SYNTAX");
    } else {
      console.log(renderReport(compute(engine.registry.allTasks())));
    }
  } else {
    console.log("ERR COMMAND");
  }
  return false;
}

function run(input) {
  const engine = createOperationEngine();
  const lines = input.split("\n");
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    if (handle(tokens, engine)) break;
  }
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { handle, run };
