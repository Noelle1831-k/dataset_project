"use strict";
// CommonJS stdin-to-stdout command router for the route planner.

const fs = require("fs");
const { CliError, tokenize, partition } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function processLine(engine, raw) {
  const tokens = tokenize(raw);
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      throw new CliError("SYNTAX");
    }
    return { text: "BYE", stop: true };
  }
  const { positionals, fields } = partition(tokens.slice(1));
  if (command === "REGISTER") {
    return { text: engine.register(positionals, fields), stop: false };
  }
  if (command === "UPDATE") {
    return { text: engine.update(positionals, fields), stop: false };
  }
  if (command === "REMOVE") {
    return { text: engine.remove(positionals, fields), stop: false };
  }
  if (command === "INSPECT") {
    return { text: engine.inspect(positionals, fields), stop: false };
  }
  if (command === "PLAN") {
    return { text: engine.plan(positionals, fields), stop: false };
  }
  if (command === "ROLLBACK") {
    return { text: engine.rollback(positionals, fields), stop: false };
  }
  if (command === "REPORT") {
    return { text: engine.report(positionals, fields), stop: false };
  }
  throw new CliError("UNKNOWN_CMD");
}

function run(input) {
  const engine = createOperationEngine(createRegistry(), createJournal());
  for (const raw of input.split("\n")) {
    if (raw.trim() === "") {
      continue;
    }
    try {
      const result = processLine(engine, raw);
      console.log(result.text);
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (!(error instanceof CliError)) {
        throw error;
      }
      console.log("ERR " + error.code);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { processLine, run };
