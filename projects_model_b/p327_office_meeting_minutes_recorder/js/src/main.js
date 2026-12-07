"use strict";

// Command router and stdin/stdout loop for the minutes recorder.
const fs = require("fs");
const { InputError, decodeCommand } = require("./lexer");
const { createEngine } = require("./ops");
const { filterRecords, leaderboard } = require("./search");
const { renderReport } = require("./metrics");
const { row } = require("./domain");

function handle(engine, command, args) {
  if (command === "REGISTER") {
    return engine.register(args);
  }
  if (command === "UPDATE") {
    return engine.update(args);
  }
  if (command === "REMOVE") {
    return engine.remove(args);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(args);
  }
  if (command === "INSPECT") {
    return engine.inspect(args);
  }
  if (command === "FILTER") {
    const rows = filterRecords(engine.registry.all(), args);
    return [`OK FILTER count=${rows.length}`, ...rows.map((record) => row(record))];
  }
  if (command === "LEADERBOARD") {
    const result = leaderboard(engine.registry.all(), args);
    const lines = [`OK LEADERBOARD metric=${result.metric} count=${result.count}`];
    result.ranked.forEach((entry, index) => {
      lines.push(`RANK rank=${index + 1} id=${entry.record.id} value=${entry.value}`);
    });
    return lines;
  }
  if (command === "REPORT") {
    return renderReport(filterRecords(engine.registry.all(), args));
  }
  throw new InputError("SYNTAX", "unknown-command");
}

function runCli(input) {
  const engine = createEngine();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const stripped = raw.trim();
    if (stripped.length === 0) {
      continue;
    }
    const first = stripped.split(/\s+/)[0].toUpperCase();
    if (first === "EXIT" || first === "QUIT") {
      break;
    }
    try {
      const decoded = decodeCommand(raw);
      const result = handle(engine, decoded.command, decoded.args);
      output.push(...result);
    } catch (error) {
      if (error instanceof InputError) {
        output.push(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
  return output.length === 0 ? "" : `${output.join("\n")}\n`;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(runCli(input));
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { handle, runCli, main };
