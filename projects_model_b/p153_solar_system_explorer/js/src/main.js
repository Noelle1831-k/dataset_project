"use strict";

const fs = require("fs");
const { CliError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterCommand, leaderboardCommand } = require("./search");

function dispatch(command, args, operations, registry) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      throw new CliError("ERR SYNTAX");
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: [operations.register(args)], stop: false };
  }
  if (command === "UPDATE") {
    return { lines: [operations.update(args)], stop: false };
  }
  if (command === "REMOVE") {
    return { lines: [operations.remove(args)], stop: false };
  }
  if (command === "INSPECT") {
    return { lines: [operations.inspect(args)], stop: false };
  }
  if (command === "FILTER") {
    return { lines: filterCommand(registry, args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: leaderboardCommand(registry, args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: [operations.rollback(args)], stop: false };
  }
  throw new CliError("ERR SYNTAX");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal(1024);
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    try {
      const parsed = parseLine(raw);
      if (parsed.command === null) {
        continue;
      }
      const result = dispatch(parsed.command, parsed.args, operations, registry);
      for (const line of result.lines) {
        process.stdout.write(line + "\n");
      }
      if (result.stop) {
        return;
      }
    } catch (error) {
      if (error instanceof CliError) {
        process.stdout.write(error.code + "\n");
      } else {
        process.stdout.write("ERR ARG\n");
      }
    }
  }
}

main();
