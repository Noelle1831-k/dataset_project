"use strict";

const fs = require("fs");
const { splitLine, parseFields } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { parseFilters, selectEntities, renderRows } = require("./search");
const { evaluateMetrics, formatReport } = require("./metrics");

const SCHEMAS = {
  REGISTER: new Set(["id", "name", "kind", "risk"]),
  UPDATE: new Set(["id", "risk", "status", "name"]),
  QUARANTINE: new Set(["id"]),
  ROLLBACK: new Set(["count"]),
  FILTER: new Set(["status", "kind", "min_risk", "max_risk", "sort", "order", "limit"]),
  REPORT: new Set(),
  EXIT: new Set(),
  QUIT: new Set(),
};

function handleCommand(engine, registry, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "FILTER") {
    const parsed = parseFilters(fields);
    if (parsed.code !== null) {
      return { lines: ["ERR " + parsed.code], stop: false };
    }
    const chosen = selectEntities(registry.allEntities(), parsed.spec);
    return { lines: renderRows(chosen), stop: false };
  }
  if (command === "REPORT") {
    const summary = evaluateMetrics(registry.allEntities());
    return { lines: [formatReport(summary)], stop: false };
  }
  let result;
  if (command === "REGISTER") {
    result = engine.register(fields);
  } else if (command === "UPDATE") {
    result = engine.update(fields);
  } else if (command === "QUARANTINE") {
    result = engine.quarantine(fields);
  } else {
    result = engine.rollback(fields);
  }
  return { lines: [result.line], stop: false };
}

function runProtocol(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const outputs = [];
  for (const raw of text.split(/\r?\n/)) {
    if (raw.trim() === "") {
      continue;
    }
    const split = splitLine(raw);
    if (split.code !== null) {
      outputs.push("ERR " + split.code);
      continue;
    }
    const command = split.tokens[0];
    const schema = SCHEMAS[command];
    if (schema === undefined) {
      outputs.push("ERR UNKNOWN_COMMAND");
      continue;
    }
    const parsed = parseFields(split.tokens.slice(1), schema);
    if (parsed.code !== null) {
      outputs.push("ERR " + parsed.code);
      continue;
    }
    const result = handleCommand(engine, registry, command, parsed.fields);
    outputs.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return outputs;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const outputs = runProtocol(text);
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
