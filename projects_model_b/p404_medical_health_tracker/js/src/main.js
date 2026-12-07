"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  return createOperationEngine(registry, journal);
}

function dispatch(engine, parsed, output) {
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    if (Object.keys(parsed.fields).length > 0) {
      output("ERR ARG");
      return false;
    }
    return true;
  }
  const result = engine.handle(parsed);
  for (const line of result.lines) {
    output(line);
  }
  return false;
}

function run(text, output) {
  const emit = output === undefined ? (line) => console.log(line) : output;
  const engine = createEngine();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const parsed = parseLine(line);
    if (parsed.error !== null) {
      emit(parsed.error);
      continue;
    }
    if (parsed.parsed === null) {
      continue;
    }
    if (dispatch(engine, parsed.parsed, emit)) {
      break;
    }
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
process.exitCode = run(input);
