"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { reportLines } = require("./metrics");
const { filterBudgets } = require("./search");

function handleLine(engine, line) {
  const parts = tokenize(line);
  const command = parts[0].toUpperCase();
  if (["EXIT", "QUIT", "EOF"].includes(command)) {
    return { lines: parts.length > 1 ? ["ERR SYNTAX"] : [], stop: true };
  }
  try {
    if (command === "CREATE") {
      return { ...engine.create(parts.slice(1)), stop: false };
    }
    if (command === "SPEND") {
      return { ...engine.spend(parts.slice(1)), stop: false };
    }
    if (command === "UPDATE") {
      return { ...engine.update(parts.slice(1)), stop: false };
    }
    if (command === "REMOVE") {
      return { ...engine.remove(parts.slice(1)), stop: false };
    }
    if (command === "FILTER") {
      return { ...filterBudgets(engine.repo, parts.slice(1)), stop: false };
    }
    if (command === "REPORT") {
      if (parts.length > 1) {
        return { ok: false, lines: ["ERR SYNTAX"], stop: false };
      }
      return { ok: true, lines: reportLines(engine.repo), stop: false };
    }
    if (command === "ROLLBACK") {
      return { ...engine.rollback(parts.slice(1)), stop: false };
    }
    return { ok: false, lines: ["ERR SYNTAX"], stop: false };
  } catch (error) {
    if (error instanceof LexError) {
      return { ok: false, lines: [`ERR ${error.code}`], stop: false };
    }
    return { ok: false, lines: ["ERR ARG"], stop: false };
  }
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const result = handleLine(engine, line);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}
