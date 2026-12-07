"use strict";

const fs = require("fs");
const { tokenize, parseKeyvals } = require("./lexer");
const { createOperationEngine } = require("./ops");

function handleLine(engine, line) {
  const tokens = tokenize(line);
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  const fields = parseKeyvals(tokens);
  if (fields === null) return { lines: ["ERR BAD_SYNTAX"], stop: false };
  let output;
  if (command === "INIT") output = engine.init(fields);
  else if (command === "REGISTER") output = engine.register(fields);
  else if (command === "UPDATE") output = engine.update(fields);
  else if (command === "REMOVE") output = engine.remove(fields);
  else if (command === "EVAL") output = engine.evaluate(fields);
  else if (command === "ROLLBACK") output = engine.rollback(fields);
  else if (command === "LEADERBOARD") output = { lines: engine.leaderboard(fields) };
  else return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  return { lines: output.lines, stop: false };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  const allLines = input.split(/\r?\n/);
  const output = [];
  for (const line of allLines) {
    if (line.trim().length === 0) continue;
    let result;
    try {
      result = handleLine(engine, line);
    } catch (error) {
      result = { lines: ["ERR BAD_SYNTAX"], stop: false };
    }
    for (const text of result.lines) output.push(text);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { handleLine, main };
