"use strict";

/** Stdin command loop and table-based dispatch for the pet trainer. */

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { applyFilter, leaderboard } = require("./search");
const { evaluateMetrics } = require("./metrics");

function handleCommand(operations, registry, journal, command, args) {
  if (command === "REGISTER") return operations.register(args);
  if (command === "TRAIN") return operations.train(args);
  if (command === "REMOVE") return operations.remove(args);
  if (command === "ROLLBACK") return operations.rollback(args);
  if (command === "FILTER") return applyFilter(registry, args);
  if (command === "LEADERBOARD") return leaderboard(registry, args);
  if (command === "REPORT") {
    return args.length === 0 ? evaluateMetrics(registry) : "ERR SYNTAX";
  }
  return "ERR COMMAND";
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    if (rawLine.trim() === "") continue;
    const parsed = tokenize(rawLine);
    if (parsed === null) {
      process.stdout.write("ERR SYNTAX\n");
      continue;
    }
    const { command, args } = parsed;
    if (command === "EXIT" || command === "QUIT") {
      if (args.length > 0) {
        process.stdout.write("ERR SYNTAX\n");
        continue;
      }
      break;
    }
    const output = handleCommand(operations, registry, journal, command, args);
    if (output !== null) process.stdout.write(`${output}\n`);
  }
}

if (require.main === module) run();

module.exports = { handleCommand, run };
