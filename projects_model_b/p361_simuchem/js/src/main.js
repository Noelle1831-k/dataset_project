"use strict";

// Table-driven command router and stdin/stdout protocol loop.

const fs = require("fs");
const { protocolError, tokenize, parseInteger, requireKeys, chooseMode } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { summaryLines, statsLines, topLines, rangeLines } = require("./metrics");

function renderReport(fields, registry) {
  requireKeys(fields, ["mode", "k", "min", "max"]);
  const mode = chooseMode(fields, ["summary", "top", "range", "stats"]);
  if (mode === "summary") {
    requireKeys(fields, ["mode"]);
    return summaryLines(registry.all(), registry.totalRuns());
  }
  if (mode === "stats") {
    requireKeys(fields, ["mode"]);
    return statsLines(registry.all());
  }
  if (mode === "top") {
    requireKeys(fields, ["mode", "k"]);
    return topLines(registry.all(), parseInteger(fields, "k", 1, 100, 5));
  }
  requireKeys(fields, ["mode", "min", "max"]);
  const low = parseInteger(fields, "min", 0, 10000, 0);
  const high = parseInteger(fields, "max", 0, 10000, 10000);
  if (low > high) {
    throw protocolError("RANGE");
  }
  return rangeLines(registry.all(), low, high);
}

function dispatch(command, fields, operations) {
  if (command === "DEFINE") {
    return operations.define(fields);
  }
  if (command === "RUN") {
    return operations.run(fields);
  }
  if (command === "UPDATE") {
    return operations.update(fields);
  }
  if (command === "REMOVE") {
    return operations.remove(fields);
  }
  if (command === "ROLLBACK") {
    return operations.rollback(fields);
  }
  throw protocolError("COMMAND");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].replace(/\r$/, "");
    if (!line.trim()) {
      continue;
    }
    try {
      const request = tokenize(line);
      if (request.command === "EXIT" || request.command === "QUIT") {
        requireKeys(request.fields, []);
        break;
      }
      const output = request.command === "REPORT"
        ? renderReport(request.fields, registry)
        : dispatch(request.command, request.fields, operations);
      for (const text of output) {
        process.stdout.write(text + "\n");
      }
    } catch (error) {
      if (error && typeof error.code === "string") {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        process.stdout.write("ERR INTERNAL\n");
      }
    }
  }
}

main();
