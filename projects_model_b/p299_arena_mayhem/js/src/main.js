"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { ProtocolError, ensureOptions, parseLine } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { createSearch } = require("./search");

function handleCommand(line, context) {
  const parsed = parseLine(line);
  if (parsed === null) return { lines: [], stop: false };
  const { command, opts } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(opts).length > 0) throw new ProtocolError("ARG");
    return { lines: [], stop: true };
  }
  let lines;
  if (command === "REGISTER") {
    lines = [context.engine.register(opts)];
  } else if (command === "ACT") {
    lines = [context.engine.act(opts)];
  } else if (command === "UPGRADE") {
    lines = [context.engine.upgrade(opts)];
  } else if (command === "ROLLBACK") {
    lines = [context.engine.rollback(opts)];
  } else if (command === "FILTER") {
    lines = context.search.filtered(opts);
  } else if (command === "LEADERBOARD") {
    lines = context.search.leaderboard(opts);
  } else if (command === "REPORT") {
    ensureOptions(opts, []);
    lines = [context.metrics.report(context.engine.getTick())];
  } else {
    throw new ProtocolError("SYNTAX");
  }
  return { lines, stop: false };
}

function run(input) {
  const registry = createRegistry();
  const context = {
    engine: createOperations(registry, createJournal()),
    search: createSearch(registry),
    metrics: evaluateMetrics(registry),
  };
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (!line) continue;
    try {
      const result = handleCommand(line, context);
      for (const output of result.lines) console.log(output);
      if (result.stop) break;
    } catch (error) {
      if (!(error instanceof ProtocolError)) throw error;
      console.log(`ERR ${error.code}`);
    }
  }
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { handleCommand, run };
