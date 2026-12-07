"use strict";

const fs = require("fs");
const { ProtocolError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { runSearch, runLeaderboard } = require("./search");
const { renderReport } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "REGISTER") return [`OK REGISTER id=${engine.register(args)}`];
  if (command === "UPDATE") return [`OK UPDATE id=${engine.update(args)}`];
  if (command === "REMOVE") return [`OK REMOVE id=${engine.remove(args)}`];
  if (command === "SEARCH") return runSearch(engine.registry, args);
  if (command === "LEADERBOARD") return runLeaderboard(engine.registry, args);
  if (command === "REPORT") {
    if (args.length > 0) throw new ProtocolError("SYNTAX", "REPORT takes no arguments");
    return renderReport(engine.registry.all());
  }
  if (command === "ROLLBACK") {
    const result = engine.rollback(args);
    return [`OK ROLLBACK undone=${result.undone} remaining=${result.remaining}`];
  }
  throw new ProtocolError("SYNTAX", "unknown command");
}

function runLines(lines, engine = createEngine()) {
  const output = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    try {
      output.push(...dispatch(engine, command, tokens.slice(1)));
    } catch (error) {
      output.push(error instanceof ProtocolError ? `ERR ${error.code}` : "ERR SYNTAX");
    }
  }
  return output;
}

function main() {
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  const output = runLines(lines);
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, runLines, main };
