"use strict";

const fs = require("fs");
const { makeError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearch } = require("./search");
const { renderReport } = require("./metrics");

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const search = createSearch(registry);

  function dispatch(command, tokens) {
    if (command === "REGISTER") return engine.handleRegister(tokens);
    if (command === "UPDATE") return engine.handleUpdate(tokens);
    if (command === "REMOVE") return engine.handleRemove(tokens);
    if (command === "ROLLBACK") return engine.handleRollback(tokens);
    if (command === "FILTER") return search.filter(tokens);
    if (command === "LEADERBOARD") return search.leaderboard(tokens);
    if (command === "REPORT") {
      if (Object.keys(tokens).length > 0) throw makeError("ARG");
      return renderReport(registry);
    }
    throw makeError("UNKNOWN");
  }

  return { dispatch };
}

function runStream(text) {
  const router = createRouter();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const trimmed = raw.trim();
    if (!trimmed) continue;
    const verb = trimmed.split(/\s+/)[0].toUpperCase();
    if (verb === "EXIT" || verb === "QUIT") break;
    try {
      const parsed = tokenize(raw);
      const output = router.dispatch(parsed.command, parsed.tokens);
      for (const line of output) console.log(line);
    } catch (error) {
      const code = error && error.code ? error.code : "INTERNAL";
      console.log(`ERR ${code}`);
    }
  }
}

if (require.main === module) {
  runStream(fs.readFileSync(0, "utf8"));
}

module.exports = { createRouter, runStream };
