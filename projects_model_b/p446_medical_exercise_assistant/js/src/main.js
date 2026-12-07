"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine } = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function handleReport(engine, args) {
  const bad = lexer.requireKeys(args, ["scope", "patient", "k", "condition"],
    ["scope"]);
  if (bad) return [bad];
  const scope = lexer.readId(args, "scope", true);
  if (scope.error) return [scope.error];
  if (scope.value === "patient") {
    const strict = lexer.requireKeys(args, ["scope", "patient"],
      ["scope", "patient"]);
    if (strict) return [strict];
    const patient = lexer.readId(args, "patient", true);
    if (patient.error) return [patient.error];
    const stats = metrics.evaluateMetrics(engine.registry, patient.value);
    if (stats === null) return ["ERR NOT_FOUND"];
    if (Object.keys(stats).length === 0) return ["ERR EMPTY"];
    const alerts = engine.alertsFor(patient.value);
    return [metrics.formatPatientReport(patient.value, stats, alerts.length)];
  }
  if (scope.value === "leaderboard") {
    const subset = Object.create(null);
    for (const key of Object.keys(args)) {
      if (key !== "scope") subset[key] = args[key];
    }
    return search.handleLeaderboard(engine.registry, subset);
  }
  return ["ERR ARG"];
}

function dispatch(engine, args, command) {
  if (command === "DEFINE") return { lines: [engine.define(args)], stop: false };
  if (command === "ENROLL") return { lines: [engine.enroll(args)], stop: false };
  if (command === "LOG") return { lines: [engine.log(args)], stop: false };
  if (command === "FILTER") {
    return { lines: search.handleFilter(engine.registry, args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(engine, args), stop: false };
  }
  if (command === "ROLLBACK") {
    const bad = lexer.requireKeys(args, ["steps"], ["steps"]);
    if (bad) return { lines: [bad], stop: false };
    const steps = lexer.parseIntArg(args, "steps", true, 0, 1, 50);
    if (steps.error) return { lines: [steps.error], stop: false };
    return {
      lines: [engine.journal.rollback(engine.registry, steps.value)],
      stop: false,
    };
  }
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function processInput(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  const rawLines = text.split(/\r?\n/);
  for (const raw of rawLines) {
    const parsed = lexer.tokenize(raw);
    if (parsed.command === null) {
      if (parsed.error) output.push(parsed.error);
      continue;
    }
    let result;
    try {
      result = dispatch(engine, parsed.args, parsed.command);
    } catch (error) {
      result = { lines: ["ERR STATE"], stop: false };
    }
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = processInput(input);
  if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
  return 0;
}

if (require.main === module) main();
module.exports = { processInput, handleReport, dispatch };
