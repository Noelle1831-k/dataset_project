"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");

function resolveLine(engine, rawLine) {
  const line = rawLine.trim();
  if (!line) {
    return { lines: [], stop: false };
  }
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: args.length === 0 ? [] : ["ERR ARG"], stop: args.length === 0 };
  }
  try {
    return { lines: engine.execute(command, args), stop: false };
  } catch (error) {
    return { lines: ["ERR INTERNAL"], stop: false };
  }
}

function run(source) {
  const engine = createOperationEngine();
  const rawLines = source.split(/\r?\n/);
  for (const rawLine of rawLines) {
    const result = resolveLine(engine, rawLine);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      return 0;
    }
  }
  return 0;
}

if (require.main === module) {
  const source = fs.readFileSync(0, "utf8");
  process.exitCode = run(source);
}

module.exports = { resolveLine, run };
