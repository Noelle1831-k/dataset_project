"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { handleFilter, handleLeaderboard } = require("./search");
const { handleReport } = require("./metrics");
const { tokenize } = require("./lexer");

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function dispatch(tokens) {
    const command = tokens[0];
    switch (command) {
      case "REGISTER":
        return engine.register(tokens);
      case "UPDATE":
        return engine.update(tokens);
      case "REMOVE":
        return engine.remove(tokens);
      case "ROLLBACK":
        return engine.rollback(tokens);
      case "FILTER":
        return handleFilter(registry, tokens);
      case "LEADERBOARD":
        return handleLeaderboard(registry, tokens);
      case "REPORT":
        return handleReport(registry, tokens);
      case "EXIT":
      case "QUIT":
        if (tokens.length > 1) {
          return { ok: false, err: "SYNTAX" };
        }
        return { ok: true, lines: [], stop: true };
      default:
        return { ok: false, err: "UNKNOWN" };
    }
  }

  return dispatch;
}

function run() {
  const dispatch = createRouter();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(tokens);
    if (result.stop === true) {
      break;
    }
    if (!result.ok) {
      console.log("ERR " + result.err);
    } else {
      for (const line of result.lines) {
        console.log(line);
      }
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { createRouter, run };
