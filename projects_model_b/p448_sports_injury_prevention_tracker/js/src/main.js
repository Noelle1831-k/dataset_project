"use strict";

const fs = require("fs");
const { asInt, asSport, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createOperations } = require("./ops");
const { createJournal } = require("./journal");
const { filterEpisodes, leaderboard } = require("./search");

const MUTATING = new Set(["REGISTER", "LOG", "UPDATE"]);

function dispatch(command, args, registry, operations) {
  if (command === "REGISTER") {
    const sport = asSport(args);
    if (sport.err !== null) {
      return { ok: false, lines: ["ERR " + sport.err] };
    }
    return operations.register(args, sport.value);
  }
  if (command === "LOG") {
    return operations.log(args);
  }
  if (command === "UPDATE") {
    return operations.update(args);
  }
  if (command === "PLAN") {
    return operations.plan(args);
  }
  if (command === "FILTER") {
    return filterEpisodes(registry, args);
  }
  if (command === "LEADERBOARD") {
    return leaderboard(registry, args);
  }
  return { ok: false, lines: ["ERR UNKNOWN_CMD"] };
}

function runProtocol(input) {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const operations = createOperations(registry);
  const output = [];
  const sourceLines = input.split(/\r?\n/);
  for (let index = 0; index < sourceLines.length; index += 1) {
    const parsed = parseLine(sourceLines[index]);
    if (parsed.command === "BLANK") {
      continue;
    }
    if (parsed.err !== null) {
      output.push("ERR " + parsed.err);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.args).length > 0) {
        output.push("ERR BAD_ARG");
        continue;
      }
      return output;
    }
    if (parsed.command === "ROLLBACK") {
      const steps = asInt(parsed.args, "steps", 1, 100);
      if (steps.err !== null) {
        output.push("ERR " + steps.err);
        continue;
      }
      if (Object.keys(parsed.args).length !== 1) {
        output.push("ERR BAD_ARG");
        continue;
      }
      const result = journal.rollback(steps.value);
      if (result.err !== null) {
        output.push("ERR " + result.err);
      } else {
        output.push("OK ROLLBACK reverted=" + String(result.reverted) +
          " remaining=" + String(result.remaining));
      }
      continue;
    }
    const snapshot = MUTATING.has(parsed.command) ? registry.snapshot() : null;
    const result = dispatch(parsed.command, parsed.args, registry, operations);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.ok && MUTATING.has(parsed.command)) {
      journal.record(snapshot, parsed.command);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = runProtocol(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { runProtocol, dispatch };
