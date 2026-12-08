"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterRows, rankRows } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(engine, command, fields) {
  if (!lexer.COMMANDS.includes(command)) throw new lexer.LexError("UNKNOWN");
  if (command === "DEFINE") return engine.define(fields);
  if (command === "UPDATE") return engine.update(fields);
  if (command === "REMOVE") return engine.remove(fields);
  if (command === "ROLLBACK") return engine.rollback(fields);
  if (command === "FILTER") return filterRows(engine.reg, fields);
  if (command === "RANK") return rankRows(engine.reg, fields);
  if (command === "REPORT") {
    lexer.requireFields(fields, []);
    return evaluateMetrics(engine.reg);
  }
  throw new lexer.LexError("UNKNOWN");
}

function run(input) {
  const engine = createOperationEngine();
  const output = [];
  const rows = input.split("\n");
  for (let index = 0; index < rows.length; index += 1) {
    const line = rows[index].trim();
    if (line.length === 0) continue;
    try {
      const parsed = lexer.tokenize(line);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        lexer.requireFields(parsed.fields, []);
        break;
      }
      const lines = dispatch(engine, parsed.command, parsed.fields);
      for (const text of lines) output.push(text);
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "ARG";
      output.push("ERR " + code);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
  process.exitCode = 0;
}

module.exports = { dispatch, run };
