"use strict";

const fs = require("fs");
const { LexError, decodeInt, requireArity, parseLine } = require("./lexer");
const { DomainError } = require("./domain");
const { createEngine } = require("./ops");
const search = require("./search");

const EXIT_WORDS = ["EXIT", "QUIT"];
const ARITY = {
  REGISTER: 2,
  CAPTURE: 4,
  EVAL: 1,
  FILTER: 2,
  LEADERBOARD: 1,
  REPORT: 1,
  ROLLBACK: 1,
  STATE: 0,
};

function runFilter(engine, args) {
  const sport = search.resolveSport(args[0]);
  const minScore = decodeInt(args[1], 0, 10000);
  return search.renderFilter(engine.repo, sport, minScore);
}

function runLeaderboard(engine, args) {
  const limit = decodeInt(args[0], 1, 100);
  return search.renderLeaderboard(engine.repo, limit);
}

function runState(engine) {
  return [
    `OK STATE athletes=${engine.repo.size()} samples=${engine.repo.sampleCount()} ` +
      `scored=${engine.repo.scoredCount()} seq=${engine.journal.size()}`,
  ];
}

function handle(engine, command, args) {
  // Every branch returns { lines, stop } so the loop owns the exit decision.
  if (EXIT_WORDS.indexOf(command) >= 0) {
    return { lines: [], stop: true };
  }
  if (!Object.prototype.hasOwnProperty.call(ARITY, command)) {
    throw new LexError("UNKNOWN_CMD");
  }
  requireArity(args, ARITY[command]);
  if (command === "REGISTER") {
    return { lines: engine.register(args), stop: false };
  }
  if (command === "CAPTURE") {
    return { lines: engine.capture(args), stop: false };
  }
  if (command === "EVAL") {
    return { lines: engine.evaluate(args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: engine.report(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: runFilter(engine, args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: runLeaderboard(engine, args), stop: false };
  }
  return { lines: runState(engine), stop: false };
}

function run(rawText) {
  const engine = createEngine();
  const output = [];
  const rawLines = rawText.split("\n");
  for (let i = 0; i < rawLines.length; i += 1) {
    let parsed;
    try {
      parsed = parseLine(rawLines[i]);
    } catch (err) {
      output.push("ERR " + err.code);
      continue;
    }
    if (parsed.command === "") {
      continue;
    }
    try {
      const result = handle(engine, parsed.command, parsed.args);
      if (result.lines.length > 0) {
        output.push(...result.lines);
      }
      if (result.stop) {
        break;
      }
    } catch (err) {
      if (err === null || err === undefined || typeof err.code !== "string") {
        throw err;
      }
      output.push("ERR " + err.code);
    }
  }
  return output;
}

function main() {
  const rawText = fs.readFileSync(0, "utf8");
  const output = run(rawText);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, handle, runFilter, runLeaderboard, runState };
