"use strict";

const fs = require("fs");
const { createError, lexLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterAthletes, leaderboard } = require("./search");

function dispatch(verb, args, registry, engine) {
  if (verb === "EXIT" || verb === "QUIT") {
    if (Object.keys(args).length > 0) {
      throw createError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  const handlers = {
    REGISTER: () => engine.register(args),
    RECRUIT: () => engine.recruit(args),
    TRAIN: () => engine.train(args),
    MATCH: () => engine.match(args),
    FILTER: () => filterAthletes(registry, args),
    LEADERBOARD: () => leaderboard(registry, args),
    ROLLBACK: () => engine.rollback(args),
  };
  if (!Object.prototype.hasOwnProperty.call(handlers, verb)) {
    throw createError("SYNTAX");
  }
  return { lines: handlers[verb](), stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const output = [];
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    try {
      const parsed = lexLine(raw);
      if (!parsed.verb) {
        continue;
      }
      const result = dispatch(parsed.verb, parsed.args, registry, engine);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error && error.code ? error.code : "SYNTAX";
      output.push(`ERR ${code}`);
    }
  }
  process.stdout.write(output.map((line) => line + "\n").join(""));
  return 0;
}

process.exitCode = run();
