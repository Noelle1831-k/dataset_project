"use strict";

const fs = require("fs");
const { ProtocolError, fail, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function dispatch(command, args, registry, journal) {
  switch (command) {
    case "REGISTER":
      return { lines: [ops.register(registry, journal, args)], stop: false };
    case "AMEND":
      return { lines: [ops.amend(registry, journal, args)], stop: false };
    case "RECORD":
      return { lines: [ops.record(registry, journal, args)], stop: false };
    case "REPORT":
      return { lines: metrics.report(registry, args), stop: false };
    case "FILTER":
      return { lines: search.filterTeams(registry, args), stop: false };
    case "LEADERBOARD":
      return { lines: search.leaderboard(registry, args), stop: false };
    case "ROLLBACK":
      return { lines: [ops.rollback(registry, journal, args)], stop: false };
    case "EXIT":
    case "QUIT":
      for (const key of Object.keys(args)) fail("ARG", key);
      return { lines: [], stop: true };
    default:
      fail("UNKNOWN", "cmd=" + command);
  }
  return { lines: [], stop: false };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const input = fs.readFileSync(0, "utf8");
  const stream = input.split(/\r?\n/);
  const output = [];
  for (let index = 0; index < stream.length; index += 1) {
    try {
      const parsed = tokenize(stream[index]);
      if (parsed === null) continue;
      const result = dispatch(parsed.command, parsed.args, registry, journal);
      for (const line of result.lines) output.push(line);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof ProtocolError) {
        output.push(`ERR ${error.code}${error.detail ? " " + error.detail : ""}`);
      } else {
        output.push("ERR INTERNAL");
      }
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
