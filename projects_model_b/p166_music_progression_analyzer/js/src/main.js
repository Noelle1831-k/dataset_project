"use strict";

const fs = require("fs");

const { EngineError, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { applyReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { applyFilter } = require("./search");

function dispatch(engine, registry, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length !== 0) throw new EngineError("BAD_ARG");
    return { lines: [], stop: true };
  }
  if (command === "DEFINE") return { lines: engine.define(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "FILTER") return { lines: applyFilter(registry, args), stop: false };
  if (command === "REPORT") return { lines: applyReport(registry, args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  throw new EngineError("UNKNOWN_COMMAND");
}

function run(inputText) {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const output = [];
  for (const raw of inputText.split(/\r?\n/)) {
    try {
      const parsed = parseLine(raw);
      if (parsed.command === null) continue;
      const result = dispatch(engine, registry, parsed.command, parsed.args);
      for (const line of result.lines) output.push(line);
      if (result.stop) break;
    } catch (failure) {
      if (!(failure instanceof EngineError)) throw failure;
      output.push("ERR " + failure.code);
    }
  }
  return output.length === 0 ? "" : output.join("\n") + "\n";
}

function main() {
  process.stdout.write(run(fs.readFileSync(0, "utf8")));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main, run };
