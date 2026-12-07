"use strict";

const fs = require("fs");
const { ProtocolError, tokenize, parseInteger, parseCell, parseDirection, requireKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function parseRunId(value) {
  return parseInteger(value, 1, 100000000);
}

function dispatch(command, fields, engine) {
  if (command === "INIT") {
    requireKeys(fields, ["level", "budget"]);
    return engine.init(parseInteger(fields.level, 1, 20), parseInteger(fields.budget, 40, 2000));
  }
  if (command === "MOVE") {
    requireKeys(fields, ["run", "dir"]);
    return engine.move(parseRunId(fields.run), parseDirection(fields.dir));
  }
  if (command === "UNDO") {
    requireKeys(fields, ["run", "count"]);
    return engine.undo(parseRunId(fields.run), parseInteger(fields.count, 1, 100));
  }
  if (command === "INSPECT") {
    requireKeys(fields, ["run"], ["cell"]);
    const runId = parseRunId(fields.run);
    let cell = null;
    if (Object.prototype.hasOwnProperty.call(fields, "cell")) {
      const run = engine.registry.get(runId);
      if (run === undefined) {
        throw new ProtocolError("NOT_FOUND");
      }
      cell = parseCell(fields.cell, run.height, run.width);
    }
    return engine.inspect(runId, cell);
  }
  if (command === "SCORE") {
    requireKeys(fields, ["run"]);
    return engine.score(parseRunId(fields.run));
  }
  if (command === "STATS") {
    requireKeys(fields, []);
    return engine.stats();
  }
  throw new ProtocolError("UNKNOWN_CMD");
}

function runCli(input) {
  const engine = createEngine(createRegistry(), createJournal());
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0) {
      continue;
    }
    try {
      const { command, fields } = tokenize(line);
      if (command === "EXIT") {
        requireKeys(fields, []);
        console.log("BYE");
        return 0;
      }
      console.log(dispatch(command, fields, engine));
    } catch (error) {
      if (error instanceof ProtocolError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runCli(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runCli, dispatch };
