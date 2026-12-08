"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const opsModule = require("./ops");
const searchModule = require("./search");
const metricsModule = require("./metrics");

function dispatch(engine, command, pairs) {
  if (command === "TASK") {
    return engine.task(pairs);
  }
  if (command === "SLOT") {
    return engine.slot(pairs);
  }
  if (command === "PROGRESS") {
    return engine.progress(pairs);
  }
  if (command === "HABIT") {
    return engine.habit(pairs);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(pairs);
  }
  if (command === "QUERY") {
    return searchModule.query(engine.registry, pairs);
  }
  if (command === "REPORT") {
    return Object.keys(pairs).length === 0 ? metricsModule.report(engine.registry) : ["ERR SYNTAX"];
  }
  return ["ERR COMMAND"];
}

function splitCommand(line) {
  const marker = line.search(/\s/);
  if (marker === -1) {
    return { command: line, rest: "" };
  }
  return {
    command: line.slice(0, marker),
    rest: line.slice(marker + 1).trim()
  };
}

function run() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = opsModule.createOperationEngine(registry, journal);
  engine.registry = registry;
  const output = [];
  const source = fs.readFileSync(0, "utf8");
  const rawLines = source.split("\n");
  for (let index = 0; index < rawLines.length; index += 1) {
    const line = rawLines[index].trim();
    if (line.length === 0) {
      continue;
    }
    const parts = splitCommand(line);
    if (parts.command === "EXIT" || parts.command === "QUIT") {
      if (parts.rest.length !== 0) {
        output.push("ERR SYNTAX");
        continue;
      }
      process.stdout.write(output.map((entry) => entry + "\n").join(""));
      return 0;
    }
    const pairs = lexer.tokenize(parts.rest);
    if (pairs === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    try {
      const lines = dispatch(engine, parts.command, pairs);
      for (const resultLine of lines) {
        output.push(resultLine);
      }
    } catch (error) {
      output.push("ERR BAD_ARG");
    }
  }
  process.stdout.write(output.map((entry) => entry + "\n").join(""));
  return 0;
}

module.exports = { run, dispatch, splitCommand };

if (require.main === module) {
  run();
}
