"use strict";

const fs = require("fs");
const { LexError, splitLine, parseSearch } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { reportLines } = require("./metrics");
const { searchCards } = require("./search");

function route(engine, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "QUIT" || command === "EXIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { lines: engine.register(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  if (command === "SEARCH") {
    return { lines: searchCards(engine.repository, parseSearch(args)), stop: false };
  }
  if (command === "REPORT") {
    if (args.length > 0) throw new LexError("SYNTAX");
    return { lines: reportLines(engine.repository, engine.tick), stop: false };
  }
  throw new LexError("UNKNOWN");
}

function run(input, write) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createEngine(repository, journal);
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) continue;
    try {
      const result = route(engine, tokens);
      for (const line of result.lines) {
        write(line + "\n");
      }
      if (result.stop) return 0;
    } catch (error) {
      if (error instanceof LexError) {
        write(`ERR ${error.code}\n`);
      } else {
        write("ERR STATE\n");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  run(input, (chunk) => process.stdout.write(chunk));
}

module.exports = { route, run };
