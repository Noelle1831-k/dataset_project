"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");

function makeEngine() {
  const reg = registry.createRegistry();
  const log = journal.createJournal();
  const operations = ops.createOperations(reg, log);
  const table = {
    REGISTER: operations.register,
    UPDATE: operations.update,
    REMOVE: operations.remove,
    FILTER: operations.filter,
    PLAN: operations.plan,
    ROLLBACK: operations.rollback,
    REPORT: operations.report,
  };
  return { reg, log, table };
}

function run() {
  const engine = makeEngine();
  const input = fs.readFileSync(0, "utf8");
  const source = input.split(/\r?\n/);
  const output = [];
  let stopped = false;
  for (let index = 0; index < source.length && !stopped; index += 1) {
    const raw = source[index];
    if (raw.trim() === "") continue;
    const parsed = lexer.parseLine(raw);
    if (parsed === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    const { command, pairs } = parsed;
    if (command === "EXIT" || command === "QUIT") {
      if (Object.keys(pairs).length > 0) {
        output.push("ERR BAD_ARG");
        continue;
      }
      stopped = true;
      continue;
    }
    engine.reg.noteCommand();
    const handler = engine.table[command];
    if (handler === undefined) {
      output.push("ERR UNKNOWN_CMD");
      continue;
    }
    let result;
    try {
      result = handler(pairs);
    } catch (error) {
      result = { status: "INTERNAL", lines: [] };
    }
    if (result.status !== "OK") {
      output.push(`ERR ${result.status}`);
      continue;
    }
    result.lines.forEach((line) => output.push(line));
  }
  process.stdout.write(output.length > 0 ? `${output.join("\n")}\n` : "");
  return 0;
}

process.exitCode = run();
