"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");
const { LexError, tokenize, requireKeys } = require("./lexer");

function createCommandLoop() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const searcher = createSearch(registry);
  const metrics = evaluateMetrics(registry, journal);

  function dispatch(line) {
    try {
      const { command, pairs } = tokenize(line);
      if (command === "EXIT" || command === "QUIT") {
        requireKeys(pairs, []);
        return { lines: [], stop: true };
      }
      if (command === "REGISTER") return { lines: engine.register(pairs).lines, stop: false };
      if (command === "CONJUGATE") return { lines: engine.conjugate(pairs).lines, stop: false };
      if (command === "UPDATE") return { lines: engine.update(pairs).lines, stop: false };
      if (command === "REMOVE") return { lines: engine.remove(pairs).lines, stop: false };
      if (command === "ROLLBACK") {
        requireKeys(pairs, []);
        return { lines: [journal.rollback(registry).line], stop: false };
      }
      if (command === "REPORT") {
        requireKeys(pairs, []);
        return { lines: metrics.report(), stop: false };
      }
      if (command === "SEARCH") return { lines: searcher.handle(pairs), stop: false };
      return { lines: ["ERR SYNTAX"], stop: false };
    } catch (error) {
      if (error instanceof LexError) return { lines: ["ERR " + error.code], stop: false };
      return { lines: ["ERR STATE"], stop: false };
    }
  }

  function run() {
    const input = fs.readFileSync(0, "utf8");
    for (const raw of input.split(/\r?\n/)) {
      if (!raw.trim()) continue;
      const result = dispatch(raw);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    }
  }

  return { dispatch, run };
}

if (require.main === module) {
  createCommandLoop().run();
}

module.exports = { createCommandLoop };
