"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { splitCommand, splitTokens } = require("./lexer");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const emitted = [];
  for (const raw of text.split("\n")) {
    const tokens = splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    const { command, pairs } = splitCommand(tokens);
    if (command === "EXIT" || command === "QUIT") {
      break;
    }
    for (const line of engine.execute(command, pairs)) {
      emitted.push(line);
    }
  }
  return emitted;
}

function main() {
  const lines = run(fs.readFileSync(0, "utf8"));
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run };
