"use strict";

const fs = require("fs");
const { InputError, parseLine } = require("./lexer");
const { createEngine } = require("./ops");

const ROUTES = {
  REGISTER: (engine, pairs) => engine.register(pairs),
  CAPTION: (engine, pairs) => engine.caption(pairs),
  UPDATE: (engine, pairs) => engine.update(pairs),
  REMOVE: (engine, pairs) => engine.remove(pairs),
  ROLLBACK: (engine, pairs) => engine.rollback(pairs),
  FILTER: (engine, pairs) => engine.filter(pairs),
  REPORT: (engine, pairs) => engine.report(pairs),
};

function processLine(engine, raw) {
  const parsed = parseLine(raw);
  if (parsed === null) {
    return { lines: [], stop: false };
  }
  const { command, pairs } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(pairs).length > 0) {
      throw new InputError("ARG");
    }
    return { lines: [], stop: true };
  }
  if (!Object.hasOwn(ROUTES, command)) {
    throw new InputError("UNKNOWN");
  }
  return { lines: ROUTES[command](engine, pairs), stop: false };
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  for (const raw of rows) {
    let result = { lines: [], stop: false };
    try {
      result = processLine(engine, raw);
      for (const line of result.lines) {
        process.stdout.write(line + "\n");
      }
    } catch (error) {
      if (error instanceof InputError) {
        process.stdout.write(`ERR ${error.code}\n`);
      } else {
        process.stdout.write("ERR STATE\n");
      }
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
