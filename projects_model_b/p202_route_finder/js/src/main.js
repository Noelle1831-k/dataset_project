"use strict";
const fs = require("fs");
const lexer = require("./lexer");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");

function run(input) {
  const repository = registry.createRegistry();
  const engine = ops.createEngine(repository, journal.createJournal());
  const handlers = {
    ADD_ROAD: engine.add,
    UPDATE_ROAD: engine.update,
    REMOVE_ROAD: engine.remove,
    INSPECT: engine.inspect,
    ROUTE: engine.route,
    FILTER: engine.filter,
    LEADERBOARD: engine.leaderboard,
    ROLLBACK: engine.rollback,
    REPORT: engine.report,
  };
  for (const raw of input.split(/\r?\n/)) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) continue;
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "EXIT" || command === "QUIT") {
      if (args.length > 0) {
        console.log("ERR BAD_ARG");
        continue;
      }
      break;
    }
    const handler = handlers[command];
    if (handler === undefined) {
      console.log("ERR UNKNOWN_CMD");
      continue;
    }
    for (const line of handler(args)) console.log(line);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
