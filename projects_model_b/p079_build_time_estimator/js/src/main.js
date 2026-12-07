"use strict";

const fs = require("fs");
const journalModule = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registryModule = require("./registry");

function dispatch(tokens, engine) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  switch (command) {
    case "EXIT":
    case "QUIT":
      if (args.length !== 0) {
        return { lines: null, error: "BAD_SYNTAX", stop: false };
      }
      return { lines: [], error: null, stop: true };
    case "REGISTER":
      return { ...engine.register(args), stop: false };
    case "UPDATE":
      return { ...engine.update(args), stop: false };
    case "REMOVE":
      return { ...engine.remove(args), stop: false };
    case "ROLLBACK":
      return { ...engine.rollback(args), stop: false };
    case "FILTER":
      return { ...engine.filter(args), stop: false };
    case "LEADERBOARD":
      return { ...engine.leaderboard(args), stop: false };
    case "REPORT":
      return { ...engine.report(args), stop: false };
    default:
      return { lines: null, error: "UNKNOWN_CMD", stop: false };
  }
}

function serve(input) {
  const engine = ops.createOperationEngine(
    registryModule.createRegistry(),
    journalModule.createJournal()
  );
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = lexer.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(tokens, engine);
    if (result.error !== null) {
      output.push(`ERR ${result.error}`);
    } else {
      for (const rendered of result.lines) {
        output.push(rendered);
      }
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = serve(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, serve };
