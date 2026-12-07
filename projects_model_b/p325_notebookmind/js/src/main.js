"use strict";

const fs = require("fs");
const { tokenize, errLine } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { runFind, runBoard } = require("./search");

function dispatch(engine, verb, fields) {
  if (verb === "EXIT" || verb === "QUIT") {
    if (fields.length > 0) {
      return { lines: [errLine("ARG")], stop: true };
    }
    return { lines: [], stop: true };
  }
  if (verb === "FIND") {
    return { lines: runFind(engine.registry, fields), stop: false };
  }
  if (verb === "BOARD") {
    return { lines: runBoard(engine.registry, fields), stop: false };
  }
  return { lines: engine.handle(verb, fields), stop: false };
}

function runStream(source) {
  const engine = createOperationEngine();
  const output = [];
  const rows = source.split(/\r?\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const text = rows[index].trim();
    if (text.length === 0) {
      continue;
    }
    const tokens = tokenize(text);
    if (tokens.verb.length === 0) {
      output.push(errLine("SYNTAX"));
      continue;
    }
    let result;
    try {
      result = dispatch(engine, tokens.verb, tokens.fields);
    } catch (error) {
      output.push(errLine("SYNTAX"));
      continue;
    }
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  const lines = runStream(source);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runStream, main };
