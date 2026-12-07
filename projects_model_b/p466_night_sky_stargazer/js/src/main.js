"use strict";

const fs = require("fs");
const { fail, parseInteger, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { formatObject, reportLine } = require("./metrics");
const { filterObjects, leaderboard, parseFilter } = require("./search");

function execute(tokens, context) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "REGISTER") {
    return { lines: [`OK REGISTERED ${context.operations.register(args)}`], stop: false };
  }
  if (command === "UPDATE") {
    return { lines: [`OK UPDATED ${context.operations.update(args)}`], stop: false };
  }
  if (command === "REMOVE") {
    return { lines: [`OK REMOVED ${context.operations.remove(args)}`], stop: false };
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) fail("SYNTAX");
    const steps = parseInteger(args[0], 0, 128);
    context.operations.rollback(steps);
    return { lines: [`OK ROLLBACK ${steps}`], stop: false };
  }
  if (command === "FILTER") {
    const selected = filterObjects(context.registry, parseFilter(args));
    return { lines: [`FILTER ${selected.length}`, ...selected.map(formatObject)], stop: false };
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) fail("SYNTAX");
    const selected = leaderboard(context.registry, parseInteger(args[0], 1, 128));
    return { lines: [`LEADERBOARD ${selected.length}`, ...selected.map(formatObject)], stop: false };
  }
  if (command === "REPORT") {
    if (args.length !== 0) fail("SYNTAX");
    return { lines: [reportLine(context.registry)], stop: false };
  }
  return fail("UNKNOWN_COMMAND");
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const context = { registry, journal, operations };
  const output = [];
  for (const line of text.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    try {
      const result = execute(tokens, context);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      output.push(`ERR ${error.code || "INTERNAL"}`);
    }
  }
  return output;
}

function main() {
  const output = run(fs.readFileSync(0, "utf8"));
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

if (require.main === module) main();

module.exports = { execute, run };
