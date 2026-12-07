"use strict";

const { readLines, splitLine } = require("./lexer");
const { createEngine } = require("./ops");

function emit(lines) {
  for (let i = 0; i < lines.length; i += 1) {
    process.stdout.write(lines[i] + "\n");
  }
}

function run() {
  const engine = createEngine();
  const lines = readLines();
  let index = 0;
  while (index < lines.length) {
    const parsed = splitLine(lines[index]);
    index += 1;
    if (parsed.verb === "") {
      continue;
    }
    const outcome = engine.handle(parsed.verb, parsed.args);
    emit(outcome.lines);
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  return run();
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, emit };
