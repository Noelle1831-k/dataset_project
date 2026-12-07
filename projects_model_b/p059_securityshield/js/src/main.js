"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { handleFilter } = require("./search");
const { handleReport } = require("./metrics");
const { CommandError, tokenize } = require("./lexer");

function dispatch(command, tokens, engine, repository) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  let lines;
  if (command === "REGISTER") lines = engine.register(tokens);
  else if (command === "UPDATE") lines = engine.update(tokens);
  else if (command === "REMOVE") lines = engine.remove(tokens);
  else if (command === "SCAN") lines = engine.scan(tokens);
  else if (command === "ROLLBACK") lines = engine.rollback(tokens);
  else if (command === "FILTER") lines = handleFilter(repository, tokens.slice(1));
  else if (command === "REPORT") lines = handleReport(repository, tokens.slice(1));
  else throw new CommandError("UNKNOWN_COMMAND");
  return { lines, stop: false };
}

function run() {
  const repository = createRegistry();
  const engine = createEngine(repository, createJournal());
  const source = fs.readFileSync(0, "utf8");
  const inputLines = source.split(/\r?\n/);
  for (let index = 0; index < inputLines.length; index += 1) {
    const tokens = tokenize(inputLines[index]);
    if (tokens.length === 0) continue;
    try {
      const result = dispatch(tokens[0], tokens, engine, repository);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof CommandError) console.log(`ERR ${error.code}`);
      else console.log("ERR UNKNOWN_COMMAND");
    }
  }
}

if (require.main === module) run();
module.exports = { dispatch, run };
