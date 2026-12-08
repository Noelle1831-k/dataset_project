/** Table-driven command router and stdin/stdout process entry point. */
"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const metrics = require("./metrics");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");

const MUTATORS = {
  INIT: "init",
  PLAN: "plan",
  COMPLETE: "complete",
  ROLLBACK: "rollback",
  INSPECT: "inspect",
};

function handleReport(fields, repository) {
  const error = lexer.requireFields(fields, ["athlete"]);
  if (error) {
    return { error, lines: [] };
  }
  const athlete = repository.getAthlete(fields.athlete);
  if (athlete === undefined) {
    return { error: "NOT_FOUND", lines: [] };
  }
  return {
    error: null,
    lines: [metrics.renderReport(athlete, repository.completedPlans(athlete.athleteId))],
  };
}

function handleLeaderboard(fields, repository) {
  const error = lexer.requireFields(fields, [], ["sport", "top"]);
  if (error) {
    return { error, lines: [] };
  }
  let sport = null;
  if (Object.prototype.hasOwnProperty.call(fields, "sport")) {
    const decoded = lexer.decodeEnum(fields, "sport", domain.SPORTS);
    if (decoded.error) {
      return { error: decoded.error, lines: [] };
    }
    sport = decoded.value;
  }
  let limit = 5;
  if (Object.prototype.hasOwnProperty.call(fields, "top")) {
    const decoded = lexer.decodeInt(fields, "top", 1, 20);
    if (decoded.error) {
      return { error: decoded.error, lines: [] };
    }
    limit = decoded.value;
  }
  return { error: null, lines: metrics.renderLeaderboard(search.leaderboard(repository, limit, sport)) };
}

function execute(command, fields, engine, repository) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) {
      return { error: "ARG", lines: [], stop: false };
    }
    return { error: null, lines: [], stop: true };
  }
  if (Object.prototype.hasOwnProperty.call(MUTATORS, command)) {
    const result = engine[MUTATORS[command]](fields);
    return { error: result.error, lines: result.line === null ? [] : [result.line], stop: false };
  }
  if (command === "REPORT") {
    const result = handleReport(fields, repository);
    return { error: result.error, lines: result.lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    const result = handleLeaderboard(fields, repository);
    return { error: result.error, lines: result.lines, stop: false };
  }
  return { error: "CMD", lines: [], stop: false };
}

function runStream(text) {
  const repository = createRegistry();
  const engine = createOperations(repository, createJournal());
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const parsed = lexer.parseLine(raw);
    if (parsed.error === "BLANK") {
      continue;
    }
    if (parsed.error) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    const result = execute(parsed.command, parsed.fields, engine, repository);
    if (result.error) {
      output.push(`ERR ${result.error}`);
      continue;
    }
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = runStream(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
