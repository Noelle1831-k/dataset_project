"use strict";

const fs = require("fs");
const { splitLine, decodeCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function run(input, sink) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = splitLine(rawLine);
    if (tokens === null) {
      sink("ERR SYNTAX\n");
      continue;
    }
    if (tokens.length === 0) {
      continue;
    }
    const decoded = decodeCommand(tokens);
    if (decoded.command === "EXIT" || decoded.command === "QUIT") {
      break;
    }
    if (decoded.command === "") {
      sink("ERR SYNTAX\n");
      continue;
    }
    let result;
    try {
      result = engine.handle(decoded.command, decoded.args);
    } catch (error) {
      result = { ok: false, lines: ["ERR INTERNAL"], stop: false };
    }
    for (const line of result.lines) {
      sink(line + "\n");
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input, (chunk) => process.stdout.write(chunk));
  process.exitCode = 0;
}

if (require.main === module) {
  main();
}

module.exports = { run };
