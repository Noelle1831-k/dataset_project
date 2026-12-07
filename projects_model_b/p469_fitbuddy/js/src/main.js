"use strict";

const fs = require("fs");
const { InputError, requireArgc, tokenize, decodeInt } = require("./lexer");
const { createMetricsEngine } = require("./metrics");
const { createOperations } = require("./ops");
const { filterCatalog, leaderboard } = require("./search");

function execute(engine, metrics, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "REGISTER") {
    requireArgc(tokens, 5, "REGISTER uid goal level equip");
    return engine.register(tokens[1], tokens[2], tokens[3], tokens[4]);
  }
  if (command === "LOG") {
    requireArgc(tokens, 5, "LOG uid exercise minutes rpe");
    return engine.log(tokens[1], tokens[2], tokens[3], tokens[4]);
  }
  if (command === "PLAN") {
    requireArgc(tokens, 2, "PLAN uid");
    return engine.plan(tokens[1]);
  }
  if (command === "FILTER") {
    requireArgc(tokens, 4, "FILTER goal level equip");
    return filterCatalog(tokens[1], tokens[2], tokens[3]);
  }
  if (command === "REPORT") {
    requireArgc(tokens, 2, "REPORT uid");
    return metrics.report(engine.registry, tokens[1]);
  }
  if (command === "LEADERBOARD") {
    requireArgc(tokens, 2, "LEADERBOARD k");
    return leaderboard(engine.registry, tokens[1]);
  }
  if (command === "ROLLBACK") {
    requireArgc(tokens, 2, "ROLLBACK n");
    const count = decodeInt(tokens[1], "n", 1, 50);
    return ["OK ROLLBACK " + String(engine.journal.rollback(engine.registry, count))];
  }
  throw new InputError("SYNTAX", command);
}

function main() {
  const engine = createOperations();
  const metrics = createMetricsEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length !== 1) {
        console.log("ERR SYNTAX");
        continue;
      }
      break;
    }
    try {
      for (const output of execute(engine, metrics, tokens)) {
        console.log(output);
      }
    } catch (error) {
      if (error instanceof InputError) {
        console.log("ERR " + error.code);
      } else {
        console.log("ERR SYNTAX");
      }
    }
  }
}

if (require.main === module) {
  main();
}

module.exports = { execute };
