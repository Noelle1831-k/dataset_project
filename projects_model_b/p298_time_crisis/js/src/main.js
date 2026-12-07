"use strict";

const fs = require("fs");
const { LexError, parseLine, readInt, requireKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal, JournalError } = require("./journal");
const { createEngine, OperationError } = require("./ops");
const { createSearch } = require("./search");
const { createMetrics } = require("./metrics");

function dispatch(command, repository, engine, journal, search, metrics) {
  if (command.verb === "EXIT" || command.verb === "QUIT") {
    if (Object.keys(command.args).length) throw new LexError("SYNTAX");
    return { lines: [], stop: true };
  }
  if (command.verb === "INIT") return { lines: [engine.initAgent(command.args)], stop: false };
  if (command.verb === "ENGAGE") return { lines: [engine.engage(command.args)], stop: false };
  if (command.verb === "RESUPPLY") return { lines: [engine.resupply(command.args)], stop: false };
  if (command.verb === "ROLLBACK") {
    requireKeys(command.args, ["steps"], ["steps"]);
    const steps = readInt(command.args, "steps", 1, 1000);
    const result = journal.rollback(repository, steps);
    return {
      lines: [`OK ROLLBACK steps=${result.steps} restored=${repository.size()} history=${result.depth}`],
      stop: false,
    };
  }
  if (command.verb === "FILTER") return { lines: search.filterAgents(repository, command.args), stop: false };
  if (command.verb === "LEADERBOARD") return { lines: metrics.leaderboard(repository, command.args), stop: false };
  if (command.verb === "REPORT") return { lines: metrics.report(repository, command.args), stop: false };
  return { lines: ["ERR UNKNOWN_COMMAND"], stop: false };
}

function handleLine(line, repository, engine, journal, search, metrics) {
  try {
    const command = parseLine(line);
    if (command === null) return { lines: [], stop: false };
    return dispatch(command, repository, engine, journal, search, metrics);
  } catch (error) {
    if (error && typeof error.code === "string") return { lines: [`ERR ${error.code}`], stop: false };
    return { lines: ["ERR BAD_ARG"], stop: false };
  }
}

function run(source) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createEngine(repository, journal);
  const search = createSearch();
  const metrics = createMetrics();
  const output = [];
  let stop = false;
  for (const line of source.split(/\r?\n/)) {
    const result = handleLine(line, repository, engine, journal, search, metrics);
    output.push(...result.lines);
    stop = result.stop;
    if (stop) break;
  }
  if (output.length) process.stdout.write(output.join("\n") + "\n");
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  run(source);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handleLine, run, main };
