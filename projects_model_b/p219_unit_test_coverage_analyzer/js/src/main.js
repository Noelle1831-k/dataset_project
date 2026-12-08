"use strict";

const fs = require("fs");
const { createEngine } = require("./ops");

const PROTOCOL_CODES = new Set([
  "SYNTAX",
  "BAD_NUMBER",
  "RANGE",
  "BAD_ID",
  "BAD_STATUS",
  "NOT_FOUND",
]);

function errorCode(error) {
  if (error && typeof error.code === "string" && error.code.length > 0) {
    return error.code;
  }
  const text = String(error && error.message ? error.message : error);
  return PROTOCOL_CODES.has(text) ? text : "INTERNAL";
}

function processLine(engine, rawLine, emit) {
  const tokens = engine.tokenize(rawLine);
  if (tokens.length === 0) {
    return false;
  }
  try {
    const result = engine.execute(tokens);
    for (const line of result.lines) {
      emit(line);
    }
    return result.stop;
  } catch (error) {
    emit(`ERR ${errorCode(error)}`);
    return false;
  }
}

function run(input, emit) {
  const engine = createEngine();
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    if (processLine(engine, rawLine, emit)) {
      break;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const write = (line) => process.stdout.write(`${line}\n`);
  return run(input, write);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { errorCode, processLine, run };
