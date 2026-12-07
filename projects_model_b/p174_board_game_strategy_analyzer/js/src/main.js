"use strict";
const fs = require("fs");
const { CliError, asInt, parseLine, requireFields } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterItems, rowText, topK } = require("./search");
const { reportLine } = require("./metrics");
function createApplication() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOperations(registry, journal);
  function handleFilter(fields) {
    if (Object.prototype.hasOwnProperty.call(fields, "id")) return ops.detail(fields);
    requireFields(fields, ["archetype"]);
    if (registry.count() === 0) throw new CliError("ERR EMPTY");
    const rows = filterItems(registry.all(), fields.archetype.toUpperCase());
    return [`OK FILTERED ${rows.length}`].concat(rows.map(rowText));
  }
  function handleLeaderboard(fields) {
    requireFields(fields, ["k"]);
    if (registry.count() === 0) throw new CliError("ERR EMPTY");
    const k = asInt(fields.k);
    if (k <= 0) throw new CliError("ERR ARG");
    const rows = topK(registry.all(), k);
    return [`OK LEADERBOARD ${rows.length}`].concat(rows.map((row, index) => `${index + 1} ${rowText(row)}`));
  }
  function handleReport(fields) {
    requireFields(fields, []);
    if (registry.count() === 0) throw new CliError("ERR EMPTY");
    return [reportLine(registry.all())];
  }
  const handlers = { REGISTER: ops.register, UPDATE: ops.update, REMOVE: ops.remove,
    ROLLBACK: ops.rollback, FILTER: handleFilter, LEADERBOARD: handleLeaderboard, REPORT: handleReport };
  function execute(line) {
    const { verb, fields } = parseLine(line);
    if (verb === null) return { lines: [], stop: false };
    if (verb === "EXIT" || verb === "QUIT") return { lines: [], stop: true };
    const handler = handlers[verb];
    if (handler === undefined) throw new CliError("ERR UNKNOWN");
    return { lines: handler(fields), stop: false };
  }
  return { execute };
}
function runLines(lines) {
  const app = createApplication();
  const output = [];
  for (const line of lines) {
    try {
      const result = app.execute(line);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      if (!(error instanceof CliError)) throw error;
      output.push(error.code);
    }
  }
  return output;
}
function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = runLines(text.split(/\r?\n/));
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}
main();
module.exports = { createApplication, runLines };
