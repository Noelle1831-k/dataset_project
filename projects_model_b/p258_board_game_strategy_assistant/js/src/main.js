"use strict";

const fs = require("fs");
const { LexError, parseFields, splitCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearch } = require("./search");
const { createMetrics } = require("./metrics");

function dispatch(app, command, fields) {
  if (command === "INIT") {
    return app.operations.initialize(fields);
  }
  if (command === "DEPLOY") {
    return app.operations.deploy(fields);
  }
  if (command === "MOVE") {
    return app.operations.move(fields);
  }
  if (command === "ENGAGE") {
    return app.operations.engage(fields);
  }
  if (command === "ROLLBACK") {
    return app.operations.rollback(fields);
  }
  if (command === "FILTER") {
    return app.search.filter(app.repository, fields);
  }
  if (command === "REPORT") {
    return app.metrics.report(app.repository, fields);
  }
  throw new LexError("UNKNOWN_COMMAND");
}

function handleLine(app, raw) {
  if (raw.trim().length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  try {
    const [command, tokens] = splitCommand(raw);
    if (command === "EXIT" || command === "QUIT") {
      return { ok: true, lines: [], stop: true };
    }
    const fields = parseFields(tokens);
    const lines = dispatch(app, command, fields);
    return { ok: true, lines, stop: false };
  } catch (error) {
    if (error instanceof LexError) {
      return { ok: false, code: error.code };
    }
    return { ok: false, code: "INTERNAL" };
  }
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const repository = createRegistry();
  const journal = createJournal();
  const app = {
    repository,
    journal,
    operations: createOperations(repository, journal),
    search: createSearch(),
    metrics: createMetrics(),
  };
  const rows = text.split(/\r?\n/);
  for (const raw of rows) {
    const result = handleLine(app, raw);
    if (result.stop) {
      break;
    }
    if (!result.ok) {
      console.log(`ERR ${result.code}`);
      continue;
    }
    for (const line of result.lines) {
      console.log(line);
    }
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { run, handleLine };
