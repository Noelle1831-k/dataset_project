"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");

const ROUTE_NAMES = ["REGISTER", "UPDATE", "START", "COMPLETE", "REMOVE",
  "FILTER", "REPORT", "ROLLBACK"];

function buildEngine() {
  const store = registry.createRegistry();
  const history = journal.createJournal();
  return ops.createOperationEngine(store, history);
}

function run(input) {
  const engine = buildEngine();
  const routes = {
    REGISTER: engine.register,
    UPDATE: engine.update,
    START: engine.start,
    COMPLETE: engine.complete,
    REMOVE: engine.remove,
    FILTER: engine.filter,
    REPORT: engine.report,
    ROLLBACK: engine.rollback,
  };
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const parsed = lexer.splitLine(raw);
    if (parsed.command === null) {
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      return 0;
    }
    const decoded = lexer.parseFields(parsed.tokens);
    if (!decoded.ok) {
      console.log(decoded.error);
      continue;
    }
    if (!ROUTE_NAMES.includes(parsed.command)) {
      console.log("ERR UNKNOWN command=" + parsed.command);
      continue;
    }
    let outcome;
    try {
      outcome = routes[parsed.command](decoded.fields);
    } catch (error) {
      console.log("ERR INTERNAL");
      continue;
    }
    if (!outcome.ok) {
      console.log(outcome.error);
      continue;
    }
    for (const line of outcome.lines) {
      console.log(line);
    }
  }
  return 0;
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  return run(source);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { buildEngine, run };
