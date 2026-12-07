"use strict";

const fs = require("fs");

const { fail, tokenize, parseFields, checkKeys, intField } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { handleFilter } = require("./search");
const { evaluateMetrics } = require("./metrics");

function handleCommand(verb, fields, context) {
  if (verb === "REGISTER") {
    return { ok: true, lines: context.ops.register(fields), stop: false };
  }
  if (verb === "ADD") {
    return { ok: true, lines: context.ops.addTask(fields), stop: false };
  }
  if (verb === "ASSIGN") {
    return { ok: true, lines: context.ops.assign(fields), stop: false };
  }
  if (verb === "AUTO") {
    return { ok: true, lines: context.ops.autoSchedule(fields), stop: false };
  }
  if (verb === "PROGRESS") {
    return { ok: true, lines: context.ops.progress(fields), stop: false };
  }
  if (verb === "REMOVE") {
    return { ok: true, lines: context.ops.remove(fields), stop: false };
  }
  if (verb === "FILTER") {
    return { ok: true, lines: handleFilter(fields, context.registry), stop: false };
  }
  if (verb === "REPORT") {
    checkKeys(fields, []);
    return { ok: true, lines: evaluateMetrics(context.registry), stop: false };
  }
  if (verb === "ROLLBACK") {
    checkKeys(fields, ["n"]);
    const requested = intField(fields, "n", 0, 1000);
    const undone = context.journal.rollback(requested);
    const line = `OK ROLLBACK undone=${undone} depth=${context.journal.depth()}`;
    return { ok: true, lines: [line], stop: false };
  }
  fail("UNKNOWN_CMD");
  return { ok: false, lines: [], stop: false };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const context = { registry, journal, ops: createOperations(registry, journal) };
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    const verb = tokens[0].toUpperCase();
    if (verb === "EXIT" || verb === "QUIT") {
      break;
    }
    try {
      const fields = parseFields(tokens.slice(1));
      const result = handleCommand(verb, fields, context);
      for (const out of result.lines) {
        console.log(out);
      }
    } catch (error) {
      const code = error && error.code ? error.code : "BAD_ARG";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, handleCommand };
