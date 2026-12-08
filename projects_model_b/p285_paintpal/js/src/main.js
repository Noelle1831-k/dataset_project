"use strict";

// CommonJS command router and deterministic stdin-to-stdout loop.

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");
const { tokenize } = require("./lexer");

function buildRouter(engine, search, metrics) {
  const mutations = {
    ADD: engine.add,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    ROLLBACK: engine.rollback,
  };

  return function dispatch(tokens) {
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "EXIT" || command === "QUIT") {
      if (args.length > 0) {
        return { lines: ["ERR BAD_SYNTAX"], stop: true };
      }
      return { lines: [], stop: true };
    }
    if (Object.prototype.hasOwnProperty.call(mutations, command)) {
      return { lines: [mutations[command](args)], stop: false };
    }
    if (command === "FILTER") {
      return { lines: search.execute(args), stop: false };
    }
    if (command === "REPORT") {
      if (args.length > 0) {
        return { lines: ["ERR BAD_SYNTAX"], stop: false };
      }
      return { lines: metrics.report(), stop: false };
    }
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  };
}

function run(stdinText, output) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const search = createSearch(registry);
  const metrics = {
    report: () => evaluateMetrics(registry, engine),
  };
  const dispatch = buildRouter(engine, search, metrics);
  for (const raw of stdinText.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(tokens);
    if (result.lines.length > 0) {
      output(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  const stdinText = fs.readFileSync(0, "utf8");
  return run(stdinText, (text) => process.stdout.write(text));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { buildRouter, run, main };
