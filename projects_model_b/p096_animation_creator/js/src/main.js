"use strict";

const fs = require("fs");
const { LexError, decodeArgs, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createOperations, MUTATIONS } = require("./ops");
const { createJournal } = require("./journal");
const { filterLines } = require("./search");
const { leaderboardLines, reportLines } = require("./metrics");

function dispatch(command, args, registry, operations) {
  if (MUTATIONS.includes(command)) {
    return operations.execute(command, args);
  }
  if (command === "FILTER") {
    return filterLines(registry, args);
  }
  if (command === "REPORT") {
    return reportLines(registry, args);
  }
  if (command === "LEADERBOARD") {
    return leaderboardLines(registry, args);
  }
  throw new LexError("UNKNOWN");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    try {
      const tokens = tokenize(line);
      const command = tokens[0].toUpperCase();
      const args = decodeArgs(tokens.slice(1));
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(args).length > 0) {
          throw new LexError("ARG");
        }
        break;
      }
      const lines = dispatch(command, args, registry, operations);
      for (const output of lines) {
        console.log(output);
      }
    } catch (error) {
      if (error instanceof LexError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
}

run();
