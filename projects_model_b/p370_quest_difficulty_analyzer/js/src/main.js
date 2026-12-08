"use strict";

const fs = require("fs");
const { LineSyntaxError, decodeCommand } = require("./lexer");
const { DomainError } = require("./domain");
const { createEngine } = require("./ops");

const EXIT_WORDS = ["EXIT", "QUIT"];

function dispatch(engine, command, fields) {
  if (command === "REGISTER") return engine.register(fields);
  if (command === "UPDATE") return engine.update(fields);
  if (command === "REMOVE") return engine.remove(fields);
  if (command === "FILTER") return engine.applyFilterCommand(fields);
  if (command === "LEADERBOARD") return engine.leaderboardCommand(fields);
  if (command === "ROLLBACK") return engine.rollback(fields);
  return ["ERR SYNTAX"];
}

function processLine(engine, line) {
  try {
    const decoded = decodeCommand(line);
    if (decoded.command === "") return null;
    if (EXIT_WORDS.includes(decoded.command)) {
      if (Object.keys(decoded.fields).length > 0) return { lines: ["ERR SYNTAX"], stop: false };
      return { lines: [], stop: true };
    }
    return { lines: dispatch(engine, decoded.command, decoded.fields), stop: false };
  } catch (error) {
    if (error instanceof LineSyntaxError) return { lines: ["ERR SYNTAX"], stop: false };
    if (error instanceof DomainError) return { lines: [`ERR ${error.code}`], stop: false };
    return { lines: ["ERR BAD_ARG"], stop: false };
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    const result = processLine(engine, line);
    if (result === null) continue;
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

main();
