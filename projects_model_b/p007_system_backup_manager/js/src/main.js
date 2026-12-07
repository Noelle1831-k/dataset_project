"use strict";

const fs = require("fs");
const { LexError, splitArgs, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { parseFilter, selectRows } = require("./search");
const { computeMetrics, renderReport, renderRows } = require("./metrics");

function dispatch(engine, verb, rawArgs) {
  switch (verb) {
    case "REGISTER":
      return [engine.register(splitArgs(rawArgs))];
    case "UPDATE":
      return [engine.update(splitArgs(rawArgs))];
    case "REMOVE":
      return [engine.remove(splitArgs(rawArgs))];
    case "RESTORE":
      return [engine.restore(splitArgs(rawArgs))];
    case "ROLLBACK":
      return [engine.rollback(splitArgs(rawArgs))];
    case "FILTER": {
      const criteria = parseFilter(splitArgs(rawArgs));
      return renderRows(selectRows(engine.registry.allItems(), criteria));
    }
    case "REPORT": {
      const args = splitArgs(rawArgs);
      if (Object.keys(args).length > 0) {
        throw new LexError("UNKNOWN_ARG");
      }
      return [renderReport(computeMetrics(engine.registry.allItems()))];
    }
    default:
      throw new LexError("UNKNOWN_CMD");
  }
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  engine.registry = registry;
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const stripped = line.trim();
    if (stripped === "") {
      continue;
    }
    const token = tokenize(stripped);
    if (token.verb === "EXIT" || token.verb === "QUIT") {
      break;
    }
    try {
      const output = dispatch(engine, token.verb, token.rawArgs);
      for (const row of output) {
        console.log(row);
      }
    } catch (error) {
      if (error instanceof LexError) {
        console.log("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
module.exports = { dispatch, run };
