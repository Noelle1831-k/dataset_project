"use strict";

const fs = require("fs");
const { CliError, tokenize, permit, need, exact } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterLines } = require("./search");
const { reportLines } = require("./metrics");

function route(command, fields, engine) {
  if (command === "REGISTER") {
    exact(fields, ["id", "title", "cat", "priority", "duration", "deadline"]);
    return { lines: engine.register(fields), stop: false };
  }
  if (command === "UPDATE") {
    exact(fields, ["id", "key", "value"]);
    return { lines: engine.update(fields), stop: false };
  }
  if (command === "REMOVE") {
    exact(fields, ["id"]);
    return { lines: engine.remove(fields), stop: false };
  }
  if (command === "SCHEDULE") {
    permit(fields, ["capacity", "category"]);
    need(fields, ["capacity"]);
    return { lines: engine.schedule(fields), stop: false };
  }
  if (command === "FILTER") {
    permit(fields, ["category", "status", "minprio"]);
    return { lines: filterLines(engine.repository.tasks(), fields), stop: false };
  }
  if (command === "REPORT") {
    exact(fields, []);
    return { lines: reportLines(engine.repository.tasks()), stop: false };
  }
  if (command === "ROLLBACK") {
    exact(fields, ["steps"]);
    return { lines: engine.rollback(fields), stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    exact(fields, []);
    return { lines: [], stop: true };
  }
  throw new CliError("UNKNOWN_CMD");
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const repository = createRegistry();
  const engine = createEngine(repository, createJournal());
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    if (line.trim().length === 0) {
      continue;
    }
    try {
      const parsed = tokenize(line);
      const outcome = route(parsed.command, parsed.fields, engine);
      for (const text of outcome.lines) {
        process.stdout.write(text + "\n");
      }
      if (outcome.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof CliError) {
        process.stdout.write(`ERR ${error.code}\n`);
      } else {
        process.stdout.write("ERR SYNTAX\n");
      }
    }
  }
  return 0;
}

module.exports = { route, run };

if (require.main === module) {
  process.exitCode = run();
}
