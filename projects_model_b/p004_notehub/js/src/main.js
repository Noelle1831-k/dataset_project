"use strict";
// Command router and stdin-to-stdout loop for NoteHub.
const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const COMMANDS = new Set([
  "REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT",
]);

function handle(command, fields, engine, registry) {
  if (command === "REGISTER") return engine.register(fields);
  if (command === "UPDATE") return engine.update(fields);
  if (command === "REMOVE") return engine.remove(fields);
  if (command === "ROLLBACK") return engine.rollback(fields);
  if (command === "FILTER") return search.applyFilter(registry, fields);
  if (command === "LEADERBOARD") return search.leaderboard(registry, fields);
  if (command === "REPORT") return metrics.evaluateMetrics(registry, fields);
  return { ok: false, code: "UNKNOWN" };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal(64);
  const engine = createOperations(registry, journal);
  const output = [];
  for (const rawLine of input.split(/\r?\n/)) {
    if (!rawLine.trim()) continue;
    const parsed = lexer.parseLine(rawLine);
    if (!parsed.ok) {
      output.push(`ERR ${parsed.code}`);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
    if (!COMMANDS.has(parsed.command)) {
      output.push("ERR UNKNOWN");
      continue;
    }
    const result = handle(parsed.command, parsed.fields, engine, registry);
    if (result.ok) {
      for (const line of result.lines) output.push(line);
    } else {
      output.push(`ERR ${result.code}`);
    }
  }
  return output.length === 0 ? "" : `${output.join("\n")}\n`;
}

if (require.main === module) {
  process.stdout.write(run(fs.readFileSync(0, "utf8")));
}

module.exports = { run };
