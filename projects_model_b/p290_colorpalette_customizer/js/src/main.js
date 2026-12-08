"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { LexError, tokenize } = require("./lexer");
const { renderReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { applyFilter, applyLeaderboard } = require("./search");

const TERMINATORS = ["EXIT", "QUIT"];

function dispatch(engine, command, tokens) {
  // A null result is the single stop signal; all other paths return text.
  if (TERMINATORS.includes(command)) {
    if (tokens.length > 0) throw new LexError("SYNTAX");
    return null;
  }
  if (command === "REGISTER") return engine.register(tokens);
  if (command === "ADJUST") return engine.adjust(tokens);
  if (command === "REMOVE") return engine.remove(tokens);
  if (command === "ROLLBACK") return engine.rollback(tokens);
  const colors = engine.registry.values();
  if (command === "FILTER") return applyFilter(colors, tokens);
  if (command === "LEADERBOARD") return applyLeaderboard(colors, tokens);
  if (command === "REPORT") {
    if (tokens.length > 0) throw new LexError("SYNTAX");
    return renderReport(colors);
  }
  throw new LexError("UNKNOWN_CMD");
}

function run(text) {
  const engine = createOperationEngine();
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    if (rawLine.trim() === "") continue;
    try {
      const parsed = tokenize(rawLine);
      const output = dispatch(engine, parsed.command, parsed.tokens);
      if (output === null) return;
      console.log(output);
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        console.log(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
