"use strict";
const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function handleReport(engine, pairs) {
  lexer.requireKeys(pairs, ["id"]);
  const id = lexer.asId(pairs, "id");
  const client = engine.state.clients[id];
  if (client === undefined) throw new lexer.CliError("NOT_FOUND");
  return [metrics.renderReport(client)];
}

function handleRollback(engine, pairs) {
  lexer.requireKeys(pairs, []);
  return engine.rollback();
}

const TABLE = {
  REGISTER: (engine, pairs) => engine.register(pairs),
  ADDEX: (engine, pairs) => engine.addExercise(pairs),
  REMOVEEX: (engine, pairs) => engine.removeExercise(pairs),
  PLAN: (engine, pairs) => engine.plan(pairs),
  LOG: (engine, pairs) => engine.logSession(pairs),
  REPORT: handleReport,
  SEARCH: (engine, pairs) => search.renderSearch(engine.state, pairs),
  BOARD: (engine, pairs) => search.renderBoard(engine.state, pairs),
  ROLLBACK: handleRollback,
};

function describeError(error) {
  return "ERR " + (error && error.code ? error.code : "BAD_ARG");
}

function run(text) {
  const engine = ops.createEngine(registry.createRegistry(), journal.createJournal());
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (!line) continue;
    let parsed;
    try {
      parsed = lexer.lexLine(line);
    } catch (error) {
      console.log(describeError(error));
      continue;
    }
    if (parsed === null) continue;
    const { command, pairs } = parsed;
    if (command === "EXIT" || command === "QUIT") return 0;
    const handler = TABLE[command];
    try {
      if (handler === undefined) throw new lexer.CliError("UNKNOWN_CMD");
      for (const output of handler(engine, pairs)) console.log(output);
    } catch (error) {
      console.log(describeError(error));
    }
  }
  return 0;
}

process.exitCode = run(fs.readFileSync(0, "utf8"));
