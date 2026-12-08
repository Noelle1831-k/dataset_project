"use strict";

const fs = require("fs");
const { lexLine, makeError } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterPlayers, leaderboard } = require("./search");
const { evaluateReport } = require("./metrics");

// Stdin -> stdout router; every failure becomes a single ERR line.

function dispatch(tokens, registry, operations) {
  const verb = tokens[0].toUpperCase();
  switch (verb) {
    case "REGISTER":
      return operations.register(tokens);
    case "UPDATE":
      return operations.update(tokens);
    case "REMOVE":
      return operations.remove(tokens);
    case "ROLLBACK":
      return operations.rollback(tokens);
    case "FILTER":
      return filterPlayers(registry, tokens);
    case "LEADERBOARD":
      return leaderboard(registry, tokens);
    case "REPORT":
      return evaluateReport(registry, tokens);
    default:
      return null;
  }
}

function renderError(err) {
  return `ERR ${err.code} ${err.field}=${err.value}`;
}

function runSession(text, write) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const lines = text.split("\n");
  for (const raw of lines) {
    const trimmed = raw.trim();
    if (trimmed.length === 0) {
      continue;
    }
    const tokens = lexLine(trimmed);
    const verb = tokens[0].toUpperCase();
    if (verb === "EXIT" || verb === "QUIT") {
      write("BYE\n");
      return 0;
    }
    try {
      const result = dispatch(tokens, registry, operations);
      if (result === null) {
        throw makeError("SYNTAX", "unknown_command", tokens[0]);
      }
      for (const line of result) {
        write(line + "\n");
      }
    } catch (err) {
      const failure = err && err.code ? err : makeError("SYNTAX", "unknown_command", tokens[0]);
      write(renderError(failure) + "\n");
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runSession(text, (line) => process.stdout.write(line));
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, renderError, runSession, main };
