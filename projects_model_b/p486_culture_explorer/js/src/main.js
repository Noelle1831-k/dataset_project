"use strict";
const fs = require("fs");
const { STOP, tokenize, commandOf } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { filterItems, leaderboard } = require("./search");
const { report, inspect } = require("./metrics");

function handle(tokens, registry, ops) {
  const command = commandOf(tokens);
  const args = tokens.slice(1);
  if (STOP.has(command)) {
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { ok: true, lines: [ops.register(args)], stop: false };
  }
  if (command === "UPDATE") {
    return { ok: true, lines: [ops.update(args)], stop: false };
  }
  if (command === "REMOVE") {
    return { ok: true, lines: [ops.remove(args)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { ok: true, lines: [ops.rollback(args)], stop: false };
  }
  if (command === "FILTER") {
    return { ok: true, lines: filterItems(registry, args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { ok: true, lines: leaderboard(registry, args), stop: false };
  }
  if (command === "REPORT") {
    const lines = args.length === 0 ? [report(registry)] : ["ERR SYNTAX"];
    return { ok: true, lines, stop: false };
  }
  if (command === "INSPECT") {
    return { ok: true, lines: [inspect(registry, args)], stop: false };
  }
  return { ok: false, lines: ["ERR SYNTAX"], stop: false };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  const lines = input.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const tokens = tokenize(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    const result = handle(tokens, registry, ops);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}
module.exports = { handle, run };
