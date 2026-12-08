"use strict";

const fs = require("fs");
const { createEngine } = require("./ops");

function runStream(engine, input) {
  let commands = 0;
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const result = engine.execute(line);
    if (result.lines.length > 0) {
      process.stdout.write(`${result.lines.join("\n")}\n`);
    }
    commands += 1;
    if (result.stop) break;
  }
  return commands;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  runStream(engine, input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runStream };
