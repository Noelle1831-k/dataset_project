"use strict";

const fs = require("fs");
const { createRepository } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { runFilter, runLeaderboard } = require("./search");
const { evaluateMetrics, renderReport } = require("./metrics");
const { tokenizeLine } = require("./lexer");

function route(command, args, engine) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: engine.register(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: runFilter(engine.repository, args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: runLeaderboard(engine.repository, args), stop: false };
  }
  if (command === "REPORT") {
    if (Object.keys(args).length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const teams = engine.repository.allTeams();
    const stats = evaluateMetrics(teams, engine.journal.history());
    return { lines: renderReport(stats), stop: false };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function runStream(text) {
  const repository = createRepository();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    if (line.trim() === "") {
      continue;
    }
    const token = tokenizeLine(line);
    if (token.error !== null) {
      output.push("ERR " + token.error);
      continue;
    }
    const result = route(token.command, token.args, engine);
    for (const item of result.lines) {
      output.push(item);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = runStream(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
