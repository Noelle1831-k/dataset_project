"use strict";

const fs = require("fs");
const { COMMANDS, EXITS, splitLine, commandOf } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearchService } = require("./search");
const { createMetricsService } = require("./metrics");

function route(tokens, services) {
  const command = commandOf(tokens);
  if (command === null) {
    return { ok: true, lines: [], stop: false };
  }
  if (EXITS.includes(command)) {
    return { ok: true, lines: [], stop: true };
  }
  if (!COMMANDS.includes(command)) {
    return { ok: false, lines: ["ERR COMMAND"], stop: false };
  }
  const args = tokens.slice(1);
  if (command === "FILTER") {
    return { ok: true, lines: services.search.filter(args), stop: false };
  }
  if (command === "REPORT") {
    return { ok: true, lines: [services.metrics.report(args)], stop: false };
  }
  return { ok: true, lines: [services.operations.apply(command, args)], stop: false };
}

function run(input) {
  const registry = createRegistry();
  const services = {
    operations: createOperationEngine(registry, createJournal()),
    search: createSearchService(registry),
    metrics: createMetricsService(registry),
  };
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = route(tokens, services);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  return run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { route, run };
