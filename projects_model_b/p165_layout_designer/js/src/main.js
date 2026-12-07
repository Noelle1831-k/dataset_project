"use strict";

const fs = require("fs");
const {
  LexError, decodeLine, checkKeys, parseId,
} = require("./lexer");
const { KINDS } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { decodeFilter, applyFilter } = require("./search");
const { createMetrics, renderFilter } = require("./metrics");

function dispatch(command, fields, engine, registry) {
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "REGISTER") return { lines: [engine.register(fields)], stop: false };
  if (command === "UPDATE") return { lines: [engine.update(fields)], stop: false };
  if (command === "REMOVE") return { lines: [engine.remove(fields)], stop: false };
  if (command === "ALIGN") return { lines: [engine.align(fields)], stop: false };
  if (command === "ROLLBACK") return { lines: [engine.rollback(fields)], stop: false };
  if (command === "FILTER") {
    return { lines: renderFilter(applyFilter(registry.all(), decodeFilter(fields))), stop: false };
  }
  if (command === "REPORT") {
    const calculator = createMetrics(registry);
    if (Object.hasOwn(fields, "id")) {
      checkKeys(fields, ["id"]);
      const eid = parseId(fields.id);
      const item = registry.get(eid);
      if (item === undefined) throw new LexError("NOT_FOUND");
      return { lines: [calculator.itemReport(item)], stop: false };
    }
    checkKeys(fields, ["scope"]);
    if (fields.scope !== "all") throw new LexError("ARG");
    return { lines: [calculator.summaryReport()], stop: false };
  }
  throw new LexError("SYNTAX");
}

function runText(text) {
  const registry = createRegistry();
  const journal = createJournal(registry.state());
  const engine = createOperationEngine(registry, journal);
  for (const raw of text.split(/\r?\n/)) {
    if (raw.trim() === "") continue;
    try {
      const { command, fields } = decodeLine(raw);
      const result = dispatch(command, fields, engine, registry);
      for (const line of result.lines) console.log(line);
      if (result.stop) return 0;
    } catch (error) {
      console.log(error instanceof LexError ? `ERR ${error.code}` : "ERR SYNTAX");
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runText(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runText, main };
