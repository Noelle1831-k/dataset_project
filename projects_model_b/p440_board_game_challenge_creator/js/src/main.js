"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const search = require("./search");

const ROUTES = {
  CREATE: (engine, pairs) => engine.create(pairs),
  CONFIG: (engine, pairs) => engine.config(pairs),
  MISSION: (engine, pairs) => engine.mission(pairs),
  SCORE: (engine, pairs) => engine.score(pairs),
  FILTER: (engine, pairs) => search.filterCommand(engine.registry, pairs),
  LEADERBOARD: (engine, pairs) => search.leaderboardCommand(engine.registry, pairs),
  ROLLBACK: (engine, pairs) => engine.rollback(pairs),
};

function dispatch(engine, cmd, pairs) {
  const handler = ROUTES[cmd];
  if (handler === undefined) {
    return ["ERR UNKNOWN_CMD"];
  }
  return handler(engine, pairs);
}

function run(input) {
  const engine = createEngine();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = tokenize(raw);
    if (!line.ok) {
      if (line.code !== "EMPTY") {
        console.log("ERR " + line.code);
      }
      continue;
    }
    if (line.cmd === "EXIT" || line.cmd === "QUIT") {
      break;
    }
    for (const rendered of dispatch(engine, line.cmd, line.pairs)) {
      console.log(rendered);
    }
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, dispatch, ROUTES };
