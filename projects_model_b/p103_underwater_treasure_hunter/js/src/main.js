// Table-driven command router and stdin/stdout protocol loop.
const fs = require("fs");
const { createExpedition } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { evaluateMetrics } = require("./metrics");

function buildEngine() {
  const initial = createExpedition();
  initial.initialized = false;
  initial.runs = [];
  const registry = createRegistry(initial);
  const journal = createJournal();
  const operations = createOperations(initial, registry, journal);
  const metrics = evaluateMetrics();
  return { operations, metrics };
}

function execute(engine, rawLine) {
  const tokens = rawLine.trim().split(/\s+/).filter((part) => part.length > 0);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  const operations = engine.operations;
  if (command === "INIT") {
    return { lines: operations.init(args), stop: false };
  }
  if (command === "DIVE") {
    return { lines: operations.dive(args), stop: false };
  }
  if (command === "COLLECT") {
    return { lines: operations.collect(args), stop: false };
  }
  if (command === "SURFACE") {
    return { lines: operations.surface(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: operations.rollback(args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: engine.metrics.renderReport(operations, args), stop: false };
  }
  return { lines: [`ERR CMD ${command}`], stop: false };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = buildEngine();
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    const result = execute(engine, line);
    for (const rendered of result.lines) {
      output.push(rendered);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { buildEngine, execute };
