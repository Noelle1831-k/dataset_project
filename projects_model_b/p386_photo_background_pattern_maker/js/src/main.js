"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function execute(engine, raw) {
  const parts = tokenize(raw);
  if (parts.length === 0) {
    return { lines: [], stop: false };
  }
  return engine.handle(parts);
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const source = input.split(/\r?\n/);
  const output = [];
  for (const raw of source) {
    const result = execute(engine, raw);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { execute, main };
