"use strict";

// stdin-driven command router and process loop.
const fs = require("fs");
const { parseLine, requireNoFields } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { renderReport } = require("./metrics");

function dispatch(engine, command, fields) {
  if (command === "REPORT") {
    try {
      requireNoFields(fields);
    } catch (error) {
      return { line: "ERR BAD_ARG", stop: false };
    }
    return { line: renderReport(engine.getState()), stop: false };
  }
  if (command === "INIT") {
    return { line: engine.initialize(fields), stop: false };
  }
  if (command === "BOOK") {
    return { line: engine.book(fields), stop: false };
  }
  if (command === "MODIFY") {
    return { line: engine.modify(fields), stop: false };
  }
  if (command === "CANCEL") {
    return { line: engine.cancel(fields), stop: false };
  }
  if (command === "STEP") {
    return { line: engine.advance(fields), stop: false };
  }
  if (command === "ROLLBACK") {
    return { line: engine.rollback(fields), stop: false };
  }
  return { line: "ERR BAD_ARG", stop: false };
}

function handleLine(engine, raw) {
  let parsed;
  try {
    parsed = parseLine(raw);
  } catch (error) {
    return { line: "ERR BAD_ARG", stop: false };
  }
  if (parsed.command === null) {
    return { line: undefined, stop: false };
  }
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    return { line: undefined, stop: true };
  }
  return dispatch(engine, parsed.command, parsed.fields);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  const output = [];
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const result = handleLine(engine, lines[index]);
    if (result.line !== undefined) {
      output.push(result.line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, handleLine, main };
