"use strict";

// Command router and the stdin -> stdout protocol loop.

const fs = require("fs");

const { ParseError, tokenizeLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { runFilter } = require("./search");
const { runReport } = require("./metrics");

const EXIT_WORDS = ["EXIT", "QUIT"];

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const table = {
    ADD: engine.applyAdd,
    LOG: engine.applyLog,
    DONE: engine.applyDone,
    REMOVE: engine.applyRemove,
    ROLLBACK: engine.applyRollback,
    FILTER: (fields) => runFilter(registry, fields),
    REPORT: (fields) => runReport(registry, fields),
  };

  function handle(line) {
    try {
      const { command, fields } = tokenizeLine(line);
      if (EXIT_WORDS.includes(command)) return { lines: [], stop: true };
      const handler = table[command];
      if (handler === undefined) return { lines: ["ERR UNKNOWN"], stop: false };
      const result = handler(fields);
      return { lines: result.lines, stop: false };
    } catch (error) {
      if (error instanceof ParseError) {
        return { lines: [`ERR ${error.code}`], stop: false };
      }
      throw error;
    }
  }

  return { handle };
}

function run(text, sink) {
  const router = createRouter();
  let written = 0;
  const rows = text.split("\n");
  for (const row of rows) {
    const line = row.trim();
    if (line === "") continue;
    const { lines, stop } = router.handle(line);
    for (const out of lines) {
      sink(out);
      written += 1;
    }
    if (stop) break;
  }
  return written;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text, (line) => process.stdout.write(`${line}\n`));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { EXIT_WORDS, createRouter, run, main };
