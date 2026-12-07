"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");

const STOP_COMMANDS = ["EXIT", "QUIT"];

function handle(engine, line) {
  const tokens = lexer.tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const decoded = lexer.decodeCommand(tokens[0]);
  if (!decoded.known) {
    return { lines: ["ERR UNKNOWN"], stop: false };
  }
  if (STOP_COMMANDS.includes(decoded.name)) {
    return { lines: [], stop: true };
  }
  const args = tokens.slice(1);
  switch (decoded.name) {
    case "REGISTER":
      return { lines: engine.register(args), stop: false };
    case "REMOVE":
      return { lines: engine.remove(args), stop: false };
    case "GRID":
      return { lines: engine.grid(args), stop: false };
    case "LAYER":
      return { lines: engine.layer(args), stop: false };
    case "FILTER":
      return { lines: engine.filter(args), stop: false };
    case "RENDER":
      return { lines: engine.render(args), stop: false };
    case "ROLLBACK":
      return { lines: engine.rollback(args), stop: false };
    default:
      return { lines: ["ERR UNKNOWN"], stop: false };
  }
}

function run(input) {
  const engine = ops.createOperationEngine(registry.createRegistry(), journal.createJournal());
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const result = handle(engine, lines[i]);
    for (let k = 0; k < result.lines.length; k += 1) {
      console.log(result.lines[k]);
    }
    if (result.stop) {
      return;
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { handle, run };
