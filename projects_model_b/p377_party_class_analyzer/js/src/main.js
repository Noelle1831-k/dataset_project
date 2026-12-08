"use strict";

const fs = require("fs");

const { tokenize, splitCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function buildEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  return createEngine(registry, journal);
}

function dispatch(engine, raw) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const { command, args } = splitCommand(tokens);
  return engine.execute(command, args);
}

function run(text) {
  const engine = buildEngine();
  const rows = String(text).split("\n");
  for (const raw of rows) {
    const result = dispatch(engine, raw);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      return 0;
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.exitCode = run(text);
  return process.exitCode;
}

if (require.main === module) {
  main();
}

module.exports = { buildEngine, dispatch, run, main };
