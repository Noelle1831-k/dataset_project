"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { dispatchReport } = require("./metrics");

function execute(parsed, registry, operations) {
  if (parsed.command === "EXIT") {
    if (Object.keys(parsed.args).length > 0) {
      return { lines: null, error: "SYNTAX", stop: false };
    }
    return { lines: ["BYE"], error: null, stop: true };
  }
  if (parsed.command === "REPORT") {
    if (!registry.initialized) {
      return { lines: null, error: "STATE", stop: false };
    }
    const report = dispatchReport(registry, parsed);
    return { lines: report.lines, error: report.error, stop: false };
  }
  const result = operations.handle(parsed);
  const lines = result.line === null ? null : [result.line];
  return { lines: lines, error: result.error, stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const records = input.split(/\r?\n/);
  const output = [];
  let stopped = false;
  for (let index = 0; index < records.length; index += 1) {
    if (stopped) break;
    const result = parseLine(records[index]);
    if (result.error) {
      output.push(`ERR ${result.error}`);
      continue;
    }
    if (result.parsed === null) continue;
    const handled = execute(result.parsed, registry, operations);
    if (handled.lines !== null) {
      for (const line of handled.lines) output.push(line);
    }
    if (handled.error !== null) output.push(`ERR ${handled.error}`);
    if (handled.stop) stopped = true;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { execute, run };
