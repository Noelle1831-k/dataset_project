"use strict";

const fs = require("fs");
const lex = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine, EngineError } = require("./ops");
const { renderReport } = require("./search");

function dispatch(command, args, engine, registry) {
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  let lines;
  if (command === "CREATE") lines = engine.create(args);
  else if (command === "TRAIN") lines = engine.train(args);
  else if (command === "EQUIP") lines = engine.equip(args);
  else if (command === "REMOVE") lines = engine.remove(args);
  else if (command === "ROLLBACK") lines = engine.rollback(args);
  else if (command === "INSPECT") lines = engine.inspect(args);
  else if (command === "REPORT") lines = renderReport(registry.all(), args);
  else throw new EngineError("UNKNOWN", `cmd=${command}`);
  return { lines, stop: false };
}

function formatError(error) {
  if (error instanceof lex.LexError) return `ERR ${error.code}`;
  if (error instanceof EngineError) {
    return error.detail ? `ERR ${error.code} ${error.detail}` : `ERR ${error.code}`;
  }
  return "ERR INTERNAL";
}

function runStream(input, output) {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createOperationEngine(registry, journal);
  for (const raw of input.split("\n")) {
    try {
      const parsed = lex.tokenize(raw);
      if (parsed === null) continue;
      const result = dispatch(parsed.command, parsed.args, engine, registry);
      for (const line of result.lines) output.write(`${line}\n`);
      if (result.stop) break;
    } catch (error) {
      output.write(`${formatError(error)}\n`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runStream(input, process.stdout);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, formatError, runStream, main };
