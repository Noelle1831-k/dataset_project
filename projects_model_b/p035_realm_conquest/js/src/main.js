"use strict";
const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");
const lexer = require("./lexer");

function handle(line, state) {
  const parts = lexer.tokenize(line);
  if (parts.length === 0) {
    return { response: null, stop: false };
  }
  const command = parts[0];
  const args = lexer.parsePairs(parts.slice(1));
  if (args === null) {
    return { response: "ERR BAD_ARGS", stop: false };
  }
  if (command === "INIT") {
    return { response: state.operations.initRealm(args), stop: false };
  }
  if (command === "RECRUIT") {
    return { response: state.operations.recruit(args), stop: false };
  }
  if (command === "MARCH") {
    return { response: state.operations.march(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { response: state.operations.rollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { response: createSearch(state.registry).select(args), stop: false };
  }
  if (command === "REPORT") {
    return { response: evaluateMetrics(state.registry).report(args), stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length !== 0) {
      return { response: "ERR BAD_ARGS", stop: false };
    }
    return { response: "OK EXIT", stop: true };
  }
  return { response: "ERR UNKNOWN_CMD", stop: false };
}

function run() {
  const registry = createRegistry();
  const state = {
    registry,
    operations: createOperations(registry, createJournal()),
  };
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const result = handle(lines[index], state);
    if (result.response !== null) {
      console.log(result.response);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, run };
