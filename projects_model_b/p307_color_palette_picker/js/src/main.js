"use strict";

const fs = require("fs");
const { parseCommand } = require("./lexer");
const { createOperationEngine, failure } = require("./ops");

function runInput(input, output) {
  const engine = createOperationEngine();
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0) {
      continue;
    }
    const parsed = parseCommand(line);
    if (parsed.error !== null) {
      output.write("ERR " + parsed.error + "\n");
      continue;
    }
    let result;
    try {
      result = engine.execute(parsed.command, parsed.args);
    } catch (error) {
      result = failure("INTERNAL");
    }
    for (const outputLine of result.lines) {
      output.write(outputLine + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const code = runInput(input, process.stdout);
  process.exitCode = code;
  return code;
}

if (require.main === module) {
  main();
}

module.exports = { runInput, main };
