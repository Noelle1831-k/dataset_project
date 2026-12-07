"use strict";

const fs = require("fs");
const { protocolError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearchService } = require("./search");

function dispatch(parsed, engine, repository, journal, search) {
  const { command, fields } = parsed;
  if (command === "REGISTER") {
    return engine.register(fields);
  }
  if (command === "UPDATE") {
    return engine.update(fields);
  }
  if (command === "REMOVE") {
    return engine.remove(fields);
  }
  if (command === "PLAY") {
    return engine.play(fields);
  }
  if (command === "ROLLBACK") {
    return journal.handle(fields, repository);
  }
  if (command === "FILTER") {
    return search.handleFilter(fields);
  }
  if (command === "LEADERBOARD") {
    return search.handleLeaderboard(fields);
  }
  throw protocolError("SYNTAX");
}

function emit(output) {
  if (output.length > 0) {
    process.stdout.write(`${output}\n`);
  }
}

function run(input) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const search = createSearchService(repository);
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = tokenize(lines[index]);
      if (parsed === null) {
        continue;
      }
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.fields).length > 0) {
          throw protocolError("ARG");
        }
        break;
      }
      emit(dispatch(parsed, engine, repository, journal, search));
    } catch (error) {
      const code = error && error.code ? error.code : "ARG";
      process.stdout.write(`ERR ${code}\n`);
    }
  }
  return 0;
}

function main() {
  return run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main, run, tokenize };
