"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function createRouter() {
  const journal = require("./journal").createJournal();
  const store = registry.createRegistry();
  const engine = ops.createOperations(store, journal);

  function execute(command, fields) {
    if (["INDEX", "UPDATE", "REMOVE", "ROLLBACK"].includes(command)) {
      return { lines: engine.apply(command, fields), stop: false };
    }
    if (command === "REPORT") {
      const report = metrics.prepareReport(fields);
      const records = store.activeRecords();
      const lines = report.mode === "stats" ? metrics.renderStats(records) : metrics.renderGroups(records, report.top);
      return { lines, stop: false };
    }
    if (command === "FILTER") {
      const criteria = search.prepareFilter(fields);
      const records = store.activeRecords();
      return { lines: metrics.renderFilter(search.filterRecords(records, criteria), criteria.limit), stop: false };
    }
    if (command === "EXIT" || command === "QUIT") {
      lexer.requireOnly(fields, []);
      return { lines: [`BYE active=${store.count()} history=${journal.size()}`], stop: true };
    }
    throw new lexer.ProtocolError("ERR SYNTAX");
  }

  return { execute };
}

function run(text) {
  const router = createRouter();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim() === "") continue;
    try {
      const parsed = lexer.parseLine(raw);
      const result = router.execute(parsed.command, parsed.fields);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof lexer.ProtocolError) output.push(error.code);
      else throw error;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { createRouter, run, main };
