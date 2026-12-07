"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");

function run(data) {
  const store = registry.createRegistry();
  const history = journal.createJournal();
  const engine = ops.createOperationEngine(store, history);
  const lines = data.split("\n");
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = engine.execute(tokens);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  run(data);
}

main();
