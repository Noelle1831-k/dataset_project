"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { commandOf, splitTokens } = require("./lexer");
const { createMetricsCalculator } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { evaluateFilter, evaluateLeaderboard } = require("./search");

function route(engine, command, tokens) {
  if (command === "FILTER") return evaluateFilter(engine.registry, tokens.slice(1));
  if (command === "LEADERBOARD") return evaluateLeaderboard(engine.registry, tokens.slice(1));
  if (command === "REPORT") return createMetricsCalculator().report(engine.registry, tokens.slice(1));
  return engine.handle(command, tokens);
}

function executeLine(engine, line) {
  const tokens = splitTokens(line);
  const command = commandOf(tokens);
  if (command === null) return { stop: false, lines: [] };
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) return { stop: false, lines: ["ERR SYNTAX"] };
    return { stop: true, lines: [] };
  }
  const reply = route(engine, command, tokens);
  return { stop: false, lines: reply.lines };
}

function run() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const source = fs.readFileSync(0, "utf8");
  const inputLines = source.split("\n");
  const output = [];
  for (let index = 0; index < inputLines.length; index += 1) {
    const line = inputLines[index].replace(/\r$/, "");
    const result = executeLine(engine, line);
    for (const text of result.lines) output.push(text);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

if (require.main === module) run();

module.exports = { route, executeLine, run };
