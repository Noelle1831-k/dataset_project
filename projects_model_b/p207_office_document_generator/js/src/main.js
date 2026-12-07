"use strict";

const fs = require("fs");
const { splitLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { applyFilter, applyRank } = require("./search");
const { applyReport, applyInspect } = require("./metrics");

const CODE_MAP = {
  syntax: "SYNTAX",
  bad: "BAD_ARG",
  exists: "EXISTS",
  not_found: "NOT_FOUND",
  empty: "EMPTY",
};

function createApplication() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function handle(line) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    try {
      if (command === "CREATE" || command === "UPDATE" ||
          command === "REMOVE" || command === "ROLLBACK") {
        return { lines: engine.dispatch(command, args), stop: false };
      }
      if (command === "FILTER") {
        return { lines: applyFilter(registry, args), stop: false };
      }
      if (command === "RANK") {
        return { lines: applyRank(registry, args), stop: false };
      }
      if (command === "REPORT") {
        if (args.length > 0) {
          return { lines: ["ERR SYNTAX"], stop: false };
        }
        return { lines: applyReport(registry), stop: false };
      }
      if (command === "INSPECT") {
        return { lines: applyInspect(registry, args), stop: false };
      }
      if (command === "EXIT" || command === "QUIT") {
        return { lines: [], stop: true };
      }
    } catch (err) {
      const code = CODE_MAP[err.code] || "UNKNOWN";
      return { lines: ["ERR " + code], stop: false };
    }
    return { lines: ["ERR UNKNOWN"], stop: false };
  }

  return { handle: handle, registry: registry, journal: journal };
}

function main() {
  const app = createApplication();
  const payload = fs.readFileSync(0, "utf8");
  const rows = payload.split("\n");
  for (const row of rows) {
    const result = app.handle(row);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
