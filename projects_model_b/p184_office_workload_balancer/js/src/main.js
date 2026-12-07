"use strict";

const fs = require("fs");
const { makeError, tokenize, asInt, rejectExtra } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createMetricsCalculator } = require("./metrics");
const { applyFilter, runLeaderboard } = require("./search");
const { createOperationEngine } = require("./ops");

/** Route one parsed command through the explicit operation table. */
function execute(engine, journal, metrics, registry, command, args) {
  if (command === "REGISTER") return engine.register(args);
  if (command === "ASSIGN") return engine.assign(args);
  if (command === "UPDATE") return engine.update(args);
  if (command === "REMOVE") return engine.remove(args);
  if (command === "FILTER") return applyFilter(registry, args, metrics.employeeLine);
  if (command === "LEADERBOARD") return runLeaderboard(registry, args, metrics);
  if (command === "ROLLBACK") {
    rejectExtra(args, ["steps"]);
    if (!Object.prototype.hasOwnProperty.call(args, "steps")) throw makeError("SYNTAX");
    return journal.rollback(asInt(args.steps, 1, 1000));
  }
  throw makeError("SYNTAX");
}

/** Run the line protocol over already-read stdin text. */
function run(input) {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const metrics = createMetricsCalculator();
  const engine = createOperationEngine(registry, journal);
  const lines = input.split(/\r?\n/);
  const output = [];
  for (const line of lines) {
    if (line.trim() === "") continue;
    try {
      const parsed = tokenize(line);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.args).length > 0) throw makeError("SYNTAX");
        break;
      }
      output.push(...execute(engine, journal, metrics, registry, parsed.command, parsed.args));
    } catch (error) {
      output.push(`ERR ${error.code || "INTERNAL"}`);
    }
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

/** CLI entry point: standard input only, standard output only. */
function main() {
  run(fs.readFileSync(0, "utf8"));
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { execute, run, main };
