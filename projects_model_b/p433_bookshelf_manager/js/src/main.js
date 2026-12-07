"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { parseInteger, parseKeyValues, tokenize } = require("./lexer");
const { createMetricsCalculator } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterBooks, leaderboard } = require("./search");

const COMMANDS = new Set(["REGISTER", "UPDATE", "REMOVE", "FILTER", "LEADERBOARD", "REPORT", "ROLLBACK"]);

function route(parts, registry, engine, journal, metrics) {
  if (parts.length === 0) return { lines: [], stop: false };
  const name = parts[0].toUpperCase();
  if (name === "EXIT" || name === "QUIT") return { lines: [], stop: true };
  if (!COMMANDS.has(name)) return { lines: ["ERR SYNTAX"], stop: false };
  if (name === "REPORT") {
    if (parts.length !== 1) return { lines: ["ERR ARG"], stop: false };
    return { lines: metrics.report(engine.counters()), stop: false };
  }
  const decoded = parseKeyValues(parts.slice(1));
  if (decoded.error) return { lines: [decoded.error], stop: false };
  const fields = decoded.fields;
  if (name === "REGISTER") return { lines: [engine.register(fields)], stop: false };
  if (name === "UPDATE") return { lines: [engine.update(fields)], stop: false };
  if (name === "REMOVE") return { lines: [engine.remove(fields)], stop: false };
  if (name === "FILTER") {
    const result = filterBooks(registry.allBooks(), fields);
    if (result.error) return { lines: [result.error], stop: false };
    return { lines: ["FILTER " + result.rows.length].concat(result.rows), stop: false };
  }
  if (name === "LEADERBOARD") {
    const result = leaderboard(registry.allBooks(), fields);
    if (result.error) return { lines: [result.error], stop: false };
    return { lines: ["LEADERBOARD " + result.rows.length].concat(result.rows), stop: false };
  }
  const steps = parseInteger(fields.steps === undefined ? "" : fields.steps, 1, 100);
  if (steps.error) return { lines: [steps.error], stop: false };
  if (Object.keys(fields).length !== 1) return { lines: ["ERR ARG"], stop: false };
  const applied = journal.rollback(steps.value, engine.restore);
  if (applied === 0) return { lines: ["ERR EMPTY"], stop: false };
  return { lines: ["OK ROLLBACK " + applied], stop: false };
}

function run(lines) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const metrics = createMetricsCalculator(registry);
  const output = [];
  for (const raw of lines) {
    const parts = tokenize(raw);
    if (parts.length === 0) continue;
    const result = route(parts, registry, engine, journal, metrics);
    output.push(...result.lines);
    if (result.stop) break;
  }
  return output;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const output = run(data.split("\n"));
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { route, run, main };
