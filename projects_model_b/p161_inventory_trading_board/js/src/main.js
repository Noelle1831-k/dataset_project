"use strict";

// Table router and the stdin -> stdout line-protocol engine loop.
const fs = require("fs");
const lexer = require("./lexer");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");

function dispatch(engine, tokens) {
  const cmd = lexer.upperToken(tokens[0]);
  switch (cmd) {
    case "REGISTER":
      return { lines: engine.register(tokens), stop: false };
    case "POST":
      return { lines: engine.post(tokens), stop: false };
    case "BUY":
      return { lines: engine.buy(tokens), stop: false };
    case "REMOVE":
      return { lines: engine.remove(tokens), stop: false };
    case "FILTER":
      return { lines: engine.filterBoard(tokens), stop: false };
    case "RATE":
      return { lines: engine.rate(tokens), stop: false };
    case "ROLLBACK":
      return { lines: engine.rollback(tokens), stop: false };
    case "EXIT":
    case "QUIT":
      return { lines: [], stop: true };
    default:
      return { lines: ["ERR UNKNOWN_CMD " + cmd], stop: false };
  }
}

function run(text) {
  const board = registry.createRegistry();
  const log = journal.createJournal();
  const engine = ops.createEngine(board, log);
  const output = [];
  const rows = text.split(/\r?\n/);
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = lexer.tokenize(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(engine, tokens);
    } catch (error) {
      result = { lines: ["ERR BAD_ARG internal"], stop: false };
    }
    for (let j = 0; j < result.lines.length; j += 1) {
      output.push(result.lines[j]);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run(fs.readFileSync(0, "utf8"));
