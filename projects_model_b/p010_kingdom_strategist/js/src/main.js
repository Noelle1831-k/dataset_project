"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const opsModule = require("./ops");
const metrics = require("./metrics");
const search = require("./search");

function renderStatus(registry, args) {
  if (!Object.prototype.hasOwnProperty.call(args, "id")) {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  const kingdom = registry.get(args.id);
  if (kingdom === undefined) {
    return { lines: ["ERR NOTFOUND"], stop: false };
  }
  return { lines: [metrics.formatStatus(kingdom)], stop: false };
}

function renderReport(registry, args) {
  const sort = args.sort === undefined ? "score" : args.sort;
  if (!search.SORTS.includes(sort)) {
    return { lines: ["ERR SORT"], stop: false };
  }
  let limit = 5;
  if (args.limit !== undefined) {
    const parsed = lexer.positive(args, "limit", 50);
    if (parsed === null) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    limit = parsed;
  }
  return { lines: metrics.formatReport(registry, sort, limit), stop: false };
}

function renderRollback(registry, journal, args) {
  const missing = lexer.requireKeys(args, ["steps"]);
  if (missing !== null) {
    return { lines: [`ERR ${missing}`], stop: false };
  }
  const steps = lexer.positive(args, "steps", 100);
  if (steps === null) {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  const state = journal.undo(steps);
  if (state === null) {
    return { lines: ["ERR RANGE"], stop: false };
  }
  registry.restore(state);
  return {
    lines: [`ROLLBACK steps=${steps} remaining=${journal.count()}`],
    stop: false,
  };
}

function handle(line, context) {
  const parsed = lexer.parseLine(line);
  if (parsed.kind === "blank") {
    return { lines: [], stop: false };
  }
  if (parsed.kind === "error") {
    return { lines: [`ERR ${parsed.code}`], stop: false };
  }
  const { command, args } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "FOUND") {
    return context.operations.found(args);
  }
  if (command === "DEVELOP") {
    return context.operations.develop(args);
  }
  if (command === "RECRUIT") {
    return context.operations.recruit(args);
  }
  if (command === "MARCH") {
    return context.operations.march(args);
  }
  if (command === "STATUS") {
    return renderStatus(context.registry, args);
  }
  if (command === "REPORT") {
    return renderReport(context.registry, args);
  }
  if (command === "ROLLBACK") {
    return renderRollback(context.registry, context.journal, args);
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function run() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const operations = opsModule.createOperations(registry, journal);
  const context = { registry, journal, operations };
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split(/\r?\n/);
  const output = [];
  let stop = false;
  for (const line of lines) {
    if (stop) {
      break;
    }
    const result = handle(line, context);
    for (const rendered of result.lines) {
      output.push(rendered);
    }
    stop = result.stop;
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, renderReport, renderRollback, renderStatus, run };
