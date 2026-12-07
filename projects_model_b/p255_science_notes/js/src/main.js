"use strict";

const fs = require("fs");
const lex = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine } = require("./ops");

function handleQuery(engine, args) {
  const mode = args.mode === undefined ? "filter" : args.mode;
  if (mode === "filter") return search.queryFilter(engine.repo, args);
  if (mode === "top") return search.queryTop(engine.repo, args);
  if (mode === "stats") return metrics.queryStats(engine.repo, args);
  throw lex.inputFault("BAD_ARG");
}

function handleCommand(engine, command, args) {
  switch (command) {
    case "EXIT":
    case "QUIT":
    case "EOF":
      return { lines: [], stop: true };
    case "CREATE":
      return { lines: engine.create(args), stop: false };
    case "NOTE":
      return { lines: engine.note(args), stop: false };
    case "UPDATE":
      return { lines: engine.update(args), stop: false };
    case "REMOVE":
      return { lines: engine.remove(args), stop: false };
    case "ROLLBACK":
      return { lines: engine.rollback(args), stop: false };
    case "QUERY":
      return { lines: handleQuery(engine, args), stop: false };
    default:
      throw lex.inputFault("SYNTAX");
  }
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].trim();
    if (line.length === 0) continue;
    try {
      const parsed = lex.tokenize(line);
      const result = handleCommand(engine, parsed.command, parsed.args);
      result.lines.forEach((item) => console.log(item));
      if (result.stop) break;
    } catch (error) {
      if (error && typeof error.code === "string") console.log(`ERR ${error.code}`);
      else console.log("ERR INTERNAL");
    }
  }
}

main();
