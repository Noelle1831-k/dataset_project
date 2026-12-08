"use strict";

const fs = require("fs");
const { SPORTS, GOALS } = require("./domain");
const { createJournal } = require("./journal");
const { tokenize, parseId, parseInteger, parseChoice } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { METRICS, rankPlans } = require("./search");
const { renderReport, renderRank } = require("./metrics");

function commandPlan(tokens, engine) {
  if (tokens.length !== 6) {
    return { lines: ["ERR ARG"] };
  }
  const planId = parseId(tokens[1]);
  const sport = parseChoice(tokens[2], SPORTS);
  const goal = parseChoice(tokens[3], GOALS);
  const weeks = parseInteger(tokens[4], 1, 12);
  const weekly = parseInteger(tokens[5], 1, 14);
  if ([planId, sport, goal, weeks, weekly].some((value) => value === null)) {
    return { lines: ["ERR ARG"] };
  }
  return engine.create(planId, sport, goal, weeks, weekly);
}

function commandLog(tokens, engine) {
  if (tokens.length !== 6) {
    return { lines: ["ERR ARG"] };
  }
  const planId = parseId(tokens[1]);
  const sets = parseInteger(tokens[2], 1, 12);
  const reps = parseInteger(tokens[3], 1, 100);
  const load = parseInteger(tokens[4], 0, 400);
  const rpe = parseInteger(tokens[5], 1, 10);
  if ([planId, sets, reps, load, rpe].some((value) => value === null)) {
    return { lines: ["ERR ARG"] };
  }
  return engine.log(planId, sets, reps, load, rpe);
}

function commandAdjust(tokens, engine) {
  if (tokens.length !== 4) {
    return { lines: ["ERR ARG"] };
  }
  const planId = parseId(tokens[1]);
  const weekly = parseInteger(tokens[2], 1, 14);
  const goal = parseChoice(tokens[3], GOALS);
  if ([planId, weekly, goal].some((value) => value === null)) {
    return { lines: ["ERR ARG"] };
  }
  return engine.adjust(planId, weekly, goal);
}

function commandReport(tokens, registry) {
  if (tokens.length !== 2) {
    return { lines: ["ERR ARG"] };
  }
  const planId = parseId(tokens[1]);
  if (planId === null) {
    return { lines: ["ERR ARG"] };
  }
  const plan = registry.get(planId);
  if (plan === undefined) {
    return { lines: ["ERR NOT_FOUND"] };
  }
  return { lines: renderReport(plan) };
}

function commandRank(tokens, registry) {
  if (tokens.length !== 4) {
    return { lines: ["ERR ARG"] };
  }
  const sport = parseChoice(tokens[1], SPORTS);
  const metric = parseChoice(tokens[2], METRICS);
  const limit = parseInteger(tokens[3], 1, 10);
  if ([sport, metric, limit].some((value) => value === null)) {
    return { lines: ["ERR ARG"] };
  }
  return { lines: renderRank(sport, metric, rankPlans(registry, sport, metric, limit)) };
}

function handle(tokens, engine, registry, journal) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { lines: tokens.length === 1 ? [] : ["ERR ARG"], stop: true };
  }
  if (command === "PLAN") {
    return Object.assign(commandPlan(tokens, engine), { stop: false });
  }
  if (command === "LOG") {
    return Object.assign(commandLog(tokens, engine), { stop: false });
  }
  if (command === "ADJUST") {
    return Object.assign(commandAdjust(tokens, engine), { stop: false });
  }
  if (command === "REPORT") {
    return Object.assign(commandReport(tokens, registry), { stop: false });
  }
  if (command === "RANK") {
    return Object.assign(commandRank(tokens, registry), { stop: false });
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = journal.undo(registry);
    if (result === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    return {
      lines: ["OK UNDO action=" + result.action + " id=" + result.planId],
      stop: false,
    };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split(/\r?\n/);
  for (let index = 0; index < rawLines.length; index += 1) {
    const raw = rawLines[index];
    if (!raw.trim()) {
      continue;
    }
    const tokens = tokenize(raw);
    if (tokens === null) {
      process.stdout.write("ERR SYNTAX\n");
      continue;
    }
    if (tokens.length === 0) {
      continue;
    }
    const result = handle(tokens, engine, registry, journal);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  return run();
}

module.exports = { commandPlan, commandLog, commandAdjust, commandReport, commandRank, handle, run, main };

if (require.main === module) {
  main();
}
