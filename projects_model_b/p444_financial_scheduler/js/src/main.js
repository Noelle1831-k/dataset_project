"use strict";
// Table-driven command router and stdin-to-stdout protocol loop.

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const STOP_COMMANDS = ["EXIT", "QUIT"];

function handle(engine, line) {
  if (lexer.isComment(line)) return { lines: [], stop: false };
  const tokenized = lexer.tokenize(line);
  if (tokenized.code !== "OK") return { lines: ["ERR " + tokenized.code], stop: false };
  const command = tokenized.tokens[0];
  if (STOP_COMMANDS.includes(command)) return { lines: [], stop: true };
  const collected = lexer.collectPairs(tokenized.tokens.slice(1));
  if (collected.code !== "OK") return { lines: ["ERR " + collected.code], stop: false };
  const pairs = collected.pairs;
  let result;
  if (command === "REGISTER") result = engine.register(pairs);
  else if (command === "UPDATE") result = engine.update(pairs);
  else if (command === "REMOVE") result = engine.remove(pairs);
  else if (command === "ROLLBACK") result = engine.rollback(pairs);
  else if (command === "FILTER") result = search.applyFilter(engine.registry, pairs);
  else if (command === "LEADERBOARD") result = search.leaderboard(engine.registry, pairs);
  else if (command === "REPORT") {
    const parsed = metrics.parseReport(pairs);
    if (parsed.code === "OK") {
      const args = parsed.args;
      const projected = metrics.project(engine.registry, args.month, args.horizon, args.budget);
      result = { code: "OK", lines: metrics.renderReport(projected) };
    } else {
      result = { code: parsed.code, lines: [] };
    }
  } else result = { code: "E_CMD", lines: [] };
  if (result.code !== "OK") return { lines: ["ERR " + result.code], stop: false };
  return { lines: result.lines, stop: false };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  engine.registry = registry;
  const output = [];
  const rows = text.split("\n");
  for (const row of rows) {
    const line = row.endsWith("\r") ? row.slice(0, -1) : row;
    const outcome = handle(engine, line);
    for (const produced of outcome.lines) output.push(produced);
    if (outcome.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { STOP_COMMANDS, handle, run };
