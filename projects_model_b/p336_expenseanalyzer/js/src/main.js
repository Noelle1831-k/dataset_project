"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");

function run(input) {
  const store = registry.createRegistry();
  const history = journal.createJournal();
  const engine = ops.createOperationEngine(store, history);
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim() === "") {
      continue;
    }
    const decoded = lexer.decodeLine(raw);
    if (decoded === null) {
      continue;
    }
    if (decoded.command === "EXIT" || decoded.command === "QUIT") {
      if (decoded.args.length > 0) {
        output.push("ERR ARGS");
        continue;
      }
      break;
    }
    for (const line of engine.execute(decoded.command, decoded.args)) {
      output.push(line);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run };
