"use strict";

const fs = require("fs");
const { LexError, parseRequest } = require("./lexer");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterRecords, leaderboard } = require("./search");
const { aggregateLines, profileLines } = require("./metrics");

function dispatch(request, engine, repository) {
  if (request.verb === "REGISTER") return engine.register(request.args);
  if (request.verb === "UPDATE") return engine.update(request.args);
  if (request.verb === "REMOVE") return engine.remove(request.args);
  if (request.verb === "ROLLBACK") return engine.rollback(request.args);
  if (request.verb === "FILTER") return filterRecords(repository, request.args);
  if (request.verb === "LEADERBOARD") {
    return leaderboard(repository, request.args);
  }
  if (request.args.id !== undefined) {
    const record = repository.get(request.args.id);
    if (record === undefined) return ["ERR NOT_FOUND"];
    return profileLines(record, repository);
  }
  return aggregateLines(repository);
}

function run() {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    try {
      const request = parseRequest(raw);
      if (request === null) continue;
      if (request.verb === "EXIT" || request.verb === "QUIT") {
        console.log("OK EXIT");
        break;
      }
      for (const line of dispatch(request, engine, repository)) {
        console.log(line);
      }
    } catch (error) {
      if (error instanceof LexError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR SYNTAX");
      }
    }
  }
}

run();
