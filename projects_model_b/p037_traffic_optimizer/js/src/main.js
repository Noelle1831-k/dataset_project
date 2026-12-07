"use strict";
const fs = require("fs");
const lex = require("./lexer");
const ops = require("./ops");
const journalModule = require("./journal");
const search = require("./search");
const metrics = require("./metrics");
const { createRegistry } = require("./registry");

function mutate(registry, journal, operation, args) {
  journal.remember(registry);
  try {
    return operation(registry, args);
  } catch (error) {
    journal.discard();
    throw error;
  }
}

function handle(registry, journal, verb, args) {
  if (verb === "EXIT" || verb === "QUIT") return null;
  if (verb === "ROLLBACK") {
    const kv = lex.parseKv(args, ["steps"]);
    return journal.rollback(registry, lex.decodeInt(kv.steps, 1, 1e6));
  }
  if (verb === "FILTER") return search.filterRoads(registry, args);
  if (verb === "REPORT") {
    if (args.length) throw new Error("SYNTAX");
    return metrics.buildReport(registry);
  }
  const table = {
    REGISTER: ops.applyRegister, UPDATE: ops.applyUpdate,
    REMOVE: ops.applyRemove, ROUTE: ops.applyRoute,
  };
  const operation = table[verb];
  if (operation === undefined) throw new Error("SYNTAX");
  if (verb === "ROUTE") return operation(registry, args);
  return mutate(registry, journal, operation, args);
}

function run() {
  const registry = createRegistry(), journal = journalModule.createJournal();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of lines) {
    const parts = lex.tokenize(line);
    if (!parts.length) continue;
    const command = lex.commandOf(parts);
    try {
      const result = handle(registry, journal, command.verb, command.args);
      if (result === null) break;
      for (const output of result) process.stdout.write(`${output}\n`);
    } catch (error) {
      const code = typeof error.message === "string" && error.message.length ? error.message : "ARG";
      process.stdout.write(`ERR ${["SYNTAX", "ARG", "EXISTS", "NOT_FOUND", "NO_ROUTE", "NO_HISTORY"].includes(code) ? code : "ARG"}\n`);
    }
  }
}

run();
module.exports = { handle, mutate, run };
