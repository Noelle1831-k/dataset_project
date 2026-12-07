"use strict";
const fs = require("fs");
const { MUTATING, ProtocolError, splitCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(command, args, context) {
  if (MUTATING.has(command) || command === "ROLLBACK") {
    return context.operations.handle(command, args);
  }
  if (command === "FILTER") return context.search.filterLines(args);
  if (command === "SUMMARY") return context.metrics.summaryLines(args);
  return context.search.leaderboardLines(args);
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const context = {
    operations: createOperations(registry, journal),
    search: createSearch(registry),
    metrics: evaluateMetrics(registry),
  };
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    try {
      const parsed = splitCommand(raw);
      if (parsed === null) continue;
      if (parsed.cmd === "EXIT") {
        if (parsed.args.length > 0) throw new ProtocolError("SYNTAX");
        break;
      }
      const lines = dispatch(parsed.cmd, parsed.args, context);
      for (const line of lines) console.log(line);
    } catch (error) {
      const code = error instanceof ProtocolError ? error.code : "INTERNAL";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = run();
module.exports = { dispatch, run };
